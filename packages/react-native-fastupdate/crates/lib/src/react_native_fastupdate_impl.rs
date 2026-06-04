use craby::prelude::*;
use rusqlite::{params, Connection, OptionalExtension};
use serde::Deserialize;
use std::fs;
use std::io::{Read, Write};
use std::path::{Path, PathBuf};

use crate::ffi::bridging::*;
use crate::generated::*;

#[derive(Deserialize)]
#[serde(rename_all = "camelCase")]
struct UpdateCheckResponse {
    download_url: String,
    download_size: f64,
    version: String,
    force: bool,
}

struct DownloadedVersionRecord {
    download_url: String,
    download_size: f64,
    version: String,
    force: bool,
    download_path: String,
}

fn sanitize_path_segment(value: &str) -> String {
    let sanitized: String = value
        .chars()
        .map(|ch| {
            if ch.is_ascii_alphanumeric() || matches!(ch, '.' | '-' | '_') {
                ch
            } else {
                '_'
            }
        })
        .collect();

    if sanitized.is_empty() {
        "unknown".to_string()
    } else {
        sanitized
    }
}

fn filename_from_url(url: &str) -> String {
    let path = url
        .split_once('?')
        .map(|(path, _)| path)
        .unwrap_or(url)
        .trim_end_matches('/');

    path.rsplit('/')
        .next()
        .filter(|name| !name.is_empty())
        .map(sanitize_path_segment)
        .unwrap_or_else(|| "update.bundle".to_string())
}

fn content_length(response: &ureq::Response, fallback: f64) -> u64 {
    response
        .header("content-length")
        .and_then(|value| value.parse::<u64>().ok())
        .or_else(|| {
            if fallback > 0.0 {
                Some(fallback as u64)
            } else {
                None
            }
        })
        .unwrap_or(0)
}

fn database_path(data_path: &str) -> PathBuf {
    Path::new(data_path)
        .join("fastupdate")
        .join("fastupdate.sqlite")
}

fn open_database(data_path: &str) -> anyhow::Result<Connection> {
    let db_path = database_path(data_path);
    if let Some(parent) = db_path.parent() {
        fs::create_dir_all(parent)?;
    }

    let conn = Connection::open(db_path)?;
    conn.execute(
        "CREATE TABLE IF NOT EXISTS downloaded_versions (
            version TEXT PRIMARY KEY NOT NULL,
            download_url TEXT NOT NULL,
            download_size REAL NOT NULL,
            force INTEGER NOT NULL,
            download_path TEXT NOT NULL
        )",
        [],
    )?;
    Ok(conn)
}

fn insert_downloaded_version(
    info: &UpdateInfo,
    download_path: &str,
    data_path: &str,
) -> anyhow::Result<()> {
    let conn = open_database(data_path)?;
    conn.execute(
        "INSERT OR IGNORE INTO downloaded_versions (
            version,
            download_url,
            download_size,
            force,
            download_path
        ) VALUES (?1, ?2, ?3, ?4, ?5)",
        params![
            info.version,
            info.download_url,
            info.download_size,
            info.force,
            download_path,
        ],
    )?;
    Ok(())
}

fn downloaded_version_from_row(
    row: &rusqlite::Row<'_>,
) -> rusqlite::Result<DownloadedVersionRecord> {
    let force: i64 = row.get(3)?;
    Ok(DownloadedVersionRecord {
        version: row.get(0)?,
        download_url: row.get(1)?,
        download_size: row.get(2)?,
        force: force != 0,
        download_path: row.get(4)?,
    })
}

fn get_latest_downloaded_version(data_path: &str) -> anyhow::Result<DownloadedVersionRecord> {
    let conn = open_database(data_path)?;
    conn.query_row(
        "SELECT version, download_url, download_size, force, download_path
        FROM downloaded_versions
        ORDER BY rowid DESC
        LIMIT 1",
        [],
        downloaded_version_from_row,
    )
    .optional()?
    .ok_or_else(|| anyhow::anyhow!("no downloaded versions found"))
}

fn get_all_downloaded_versions(data_path: &str) -> anyhow::Result<Vec<DownloadedVersionRecord>> {
    let conn = open_database(data_path)?;
    let mut statement = conn.prepare(
        "SELECT version, download_url, download_size, force, download_path
        FROM downloaded_versions
        ORDER BY rowid DESC",
    )?;
    let records = statement
        .query_map([], downloaded_version_from_row)?
        .collect::<rusqlite::Result<Vec<_>>>()?;
    Ok(records)
}

fn into_downloaded_version(record: DownloadedVersionRecord) -> DownloadedVersion {
    DownloadedVersion {
        download_url: record.download_url,
        download_size: record.download_size,
        version: record.version,
        force: record.force,
        download_path: record.download_path,
    }
}

pub struct ReactNativeFastupdate {
    ctx: Context,
    setting: Option<UpdateSetting>,
}

#[craby_module]
impl ReactNativeFastupdateSpec for ReactNativeFastupdate {
    fn new(ctx: Context) -> Self {
        Self { ctx, setting: None }
    }

    fn setup(&mut self, setting: UpdateSetting) -> Void {
        self.setting = Some(setting);
    }

    fn check_update(&mut self) -> Promise<UpdateInfo> {
        let setting = self
            .setting
            .as_ref()
            .ok_or_else(|| anyhow::anyhow!("setup must be called before checkUpdate"))?;

        let url = format!("{}/updates/check", setting.domain.trim_end_matches('/'));
        let response = match ureq::get(&url).call() {
            Ok(response) => response,
            Err(ureq::Error::Status(status, response)) => {
                let body = response.into_string().unwrap_or_default();
                return Err(anyhow::anyhow!(
                    "checkUpdate failed with status {} from {}: {}",
                    status,
                    url,
                    body
                ));
            }
            Err(error) => return Err(error.into()),
        };

        let body = response.into_string()?;
        let update: UpdateCheckResponse = serde_json::from_str(&body)?;

        Ok(UpdateInfo {
            download_url: update.download_url,
            download_size: update.download_size,
            version: update.version,
            force: update.force,
        })
    }

    fn download_update(&mut self, info: UpdateInfo) -> Promise<String> {
        self.emit(ReactNativeFastupdateSignal::OnDownloadStart);

        let result = (|| -> anyhow::Result<String> {
            self.setting
                .as_ref()
                .ok_or_else(|| anyhow::anyhow!("setup must be called before downloadUpdate"))?;

            if info.download_url.trim().is_empty() {
                return Err(anyhow::anyhow!("downloadUrl is empty"));
            }

            let response = match ureq::get(&info.download_url).call() {
                Ok(response) => response,
                Err(ureq::Error::Status(status, response)) => {
                    let body = response.into_string().unwrap_or_default();
                    return Err(anyhow::anyhow!(
                        "downloadUpdate failed with status {} from {}: {}",
                        status,
                        info.download_url,
                        body
                    ));
                }
                Err(error) => return Err(error.into()),
            };

            let total_bytes = content_length(&response, info.download_size);
            let version_dir = sanitize_path_segment(&info.version);
            let file_name = filename_from_url(&info.download_url);
            let download_dir = Path::new(&self.ctx.data_path)
                .join("fastupdate")
                .join("updates")
                .join(version_dir);
            fs::create_dir_all(&download_dir)?;

            let final_path = download_dir.join(file_name);
            let temp_path = temp_path_for(&final_path);

            let mut reader = response.into_reader();
            let mut file = fs::File::create(&temp_path)?;
            let mut buffer = [0_u8; 64 * 1024];
            let mut downloaded = 0_u64;

            loop {
                let read = reader.read(&mut buffer)?;
                if read == 0 {
                    break;
                }

                file.write_all(&buffer[..read])?;
                downloaded += read as u64;

                if total_bytes > 0 {
                    self.emit(ReactNativeFastupdateSignal::OnDownloadProgress(
                        ProgressEvent {
                            progress: downloaded as f64 / total_bytes as f64,
                        },
                    ));
                }
            }

            file.flush()?;
            drop(file);

            fs::rename(&temp_path, &final_path)?;

            let final_path = final_path.to_string_lossy().into_owned();
            insert_downloaded_version(&info, &final_path, &self.ctx.data_path)?;

            self.emit(ReactNativeFastupdateSignal::OnDownloadProgress(
                ProgressEvent { progress: 1.0 },
            ));

            Ok(final_path)
        })();

        match result {
            Ok(path) => {
                self.emit(ReactNativeFastupdateSignal::OnDownloadSucceed);
                Ok(path)
            }
            Err(error) => {
                let reason = error.to_string();
                self.emit(ReactNativeFastupdateSignal::OnDownloadFailed(ModuleError {
                    reason,
                }));
                Err(error)
            }
        }
    }

    fn get_latest_version(&mut self) -> Promise<DownloadedVersion> {
        let record = get_latest_downloaded_version(&self.ctx.data_path)?;
        Ok(into_downloaded_version(record))
    }

    fn get_all_versions(&mut self) -> Promise<Vec<DownloadedVersion>> {
        let records = get_all_downloaded_versions(&self.ctx.data_path)?;
        Ok(records.into_iter().map(into_downloaded_version).collect())
    }
}

fn temp_path_for(path: &Path) -> PathBuf {
    let mut temp_path = path.to_path_buf();
    let extension = path
        .extension()
        .and_then(|value| value.to_str())
        .map(|value| format!("{value}.tmp"))
        .unwrap_or_else(|| "tmp".to_string());
    temp_path.set_extension(extension);
    temp_path
}
