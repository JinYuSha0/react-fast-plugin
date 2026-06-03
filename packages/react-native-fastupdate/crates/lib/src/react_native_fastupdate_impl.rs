use craby::prelude::*;

use crate::ffi::bridging::*;
use crate::generated::*;

pub struct ReactNativeFastupdate {
    ctx: Context,
    setting: Option<UpdateSetting>,
}

#[craby_module]
impl ReactNativeFastupdateSpec for ReactNativeFastupdate {
    fn new(ctx: Context) -> Self {
        Self {
            ctx,
            setting: None,
        }
    }

    fn setup(&mut self, setting: UpdateSetting) -> Void {
        self.setting = Some(setting);
    }

    fn check_update(&mut self) -> Promise<UpdateInfo> {
        let _setting = self
            .setting
            .as_ref()
            .ok_or_else(|| anyhow::anyhow!("setup must be called before checkUpdate"))?;

        Ok(UpdateInfo::default())
    }

    fn download_update(&mut self, _info: UpdateInfo) -> Promise<Void> {
        let _setting = self
            .setting
            .as_ref()
            .ok_or_else(|| anyhow::anyhow!("setup must be called before downloadUpdate"))?;
        
        self.emit(ReactNativeFastupdateSignal::OnDownloadStart);
        self.emit(ReactNativeFastupdateSignal::OnDownloadSucceed);
        Ok(())
    }
}
