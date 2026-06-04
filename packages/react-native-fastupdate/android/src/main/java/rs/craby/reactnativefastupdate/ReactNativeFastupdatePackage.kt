package rs.craby.reactnativefastupdate

import android.content.Context
import com.facebook.react.BaseReactPackage
import com.facebook.react.bridge.NativeModule
import com.facebook.react.bridge.ReactApplicationContext
import com.facebook.react.bridge.ReactContextBaseJavaModule
import com.facebook.react.module.model.ReactModuleInfo
import com.facebook.react.module.model.ReactModuleInfoProvider
import com.facebook.react.turbomodule.core.interfaces.TurboModule
import com.facebook.soloader.SoLoader
import javax.annotation.Nonnull

data class DownloadedVersion(
  val downloadUrl: String,
  val downloadSize: Double,
  val version: String,
  val force: Boolean,
  val downloadPath: String,
)

class ReactNativeFastupdatePackage : BaseReactPackage() {
  companion object {
    val JNI_PREPARE_MODULE_NAME = setOf(
      "__crabyReactNativeFastupdate_JNI_prepare__"
    )

    @Volatile
    private var libraryLoaded = false

    @Volatile
    private var initializedDataPath: String? = null

    @JvmStatic
    fun initialize(context: Context) {
      ensureLibraryLoaded()
      val dataPath = context.applicationContext.filesDir.absolutePath
      if (initializedDataPath != dataPath) {
        nativeSetDataPath(dataPath)
        initializedDataPath = dataPath
      }
    }

    @JvmStatic
    fun getLatestVersion(): DownloadedVersion {
      ensureInitialized()
      return nativeGetLatestVersion()
    }

    @JvmStatic
    fun getAllVersions(): Array<DownloadedVersion> {
      ensureInitialized()
      return nativeGetAllVersions()
    }

    private fun ensureLibraryLoaded() {
      if (libraryLoaded) {
        return
      }

      synchronized(this) {
        if (!libraryLoaded) {
          SoLoader.loadLibrary("cxx-react-native-fastupdate")
          libraryLoaded = true
        }
      }
    }

    private fun ensureInitialized() {
      ensureLibraryLoaded()
      check(initializedDataPath != null) {
        "ReactNativeFastupdatePackage.initialize(context) must be called before native fastupdate queries"
      }
    }

    @JvmStatic
    private external fun nativeSetDataPath(dataPath: String)

    @JvmStatic
    private external fun nativeGetLatestVersion(): DownloadedVersion

    @JvmStatic
    private external fun nativeGetAllVersions(): Array<DownloadedVersion>
  }

  override fun getModule(name: String, reactContext: ReactApplicationContext): NativeModule? {
    if (name in JNI_PREPARE_MODULE_NAME) {
      initialize(reactContext)
      return ReactNativeFastupdatePackage.TurboModulePlaceholder(reactContext, name)
    }
    return null
  }

  override fun getReactModuleInfoProvider(): ReactModuleInfoProvider {
    return ReactModuleInfoProvider {
      val moduleInfos: MutableMap<String, ReactModuleInfo> = HashMap()
      JNI_PREPARE_MODULE_NAME.forEach { name ->
        moduleInfos[name] = ReactModuleInfo(
          name,
          name,
          false,  // canOverrideExistingModule
          false,  // needsEagerInit
          false,  // isCxxModule
          true,  // isTurboModule
        )
      }
      moduleInfos
    }
  }

  class TurboModulePlaceholder(reactContext: ReactApplicationContext?, private val name: String) :
    ReactContextBaseJavaModule(reactContext),
    TurboModule {
    @Nonnull
    override fun getName(): String {
      return name
    }
  }
}
