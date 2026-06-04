import type { NativeModule, Signal } from "craby-modules";
import { NativeModuleRegistry } from "craby-modules";

interface UpdateSetting {
  domain: string;
}

interface UpdateInfo {
  downloadUrl: string;
  downloadSize: number;
  version: string;
  force: boolean;
}

interface DownloadedVersion {
  downloadUrl: string;
  downloadSize: number;
  version: string;
  force: boolean;
  downloadPath: string;
}

export interface ProgressEvent {
  progress: number;
}

export interface ModuleError {
  reason: string;
}

interface Spec extends NativeModule {
  setup(setting: UpdateSetting): void;
  checkUpdate(): Promise<UpdateInfo>;
  downloadUpdate(info: UpdateInfo): Promise<string>;
  getLatestVersion(): Promise<DownloadedVersion>;
  getAllVersions(): Promise<DownloadedVersion[]>;

  onDownloadStart: Signal;
  onDownloadSucceed: Signal;
  onDownloadFailed: Signal<ModuleError>;
  onDownloadProgress: Signal<ProgressEvent>;
}

export default NativeModuleRegistry.getEnforcing<Spec>("ReactNativeFastupdate");
