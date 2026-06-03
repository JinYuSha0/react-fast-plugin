# Android 如何访问 Rust 方法

本文说明当前项目里 Android 端是如何调用 Rust 代码的。

## 总体调用链

Android 并不是直接运行 `.rs` 源码，而是调用 Rust 编译后的 native library。

当前链路是：

```text
App.tsx
  -> ReactNativeFastupdate.checkUpdate()
  -> C++ TurboModule / JSI
  -> cxx bridge
  -> Rust react_native_fastupdate_impl.rs
```

构建时，`craby build` 会把 Rust 代码编译成静态库：

```text
android/src/main/jni/libs/<abi>/libreactnativefastupdate-prebuilt.a
```

Android CMake 再把这个静态库链接进：

```text
libcxx-react-native-fastupdate.so
```

最终 React Native 在 Android 上加载的是这个 `.so`。

## 关键文件

### Kotlin Package

文件：

```text
packages/react-native-fastupdate/android/src/main/java/rs/craby/reactnativefastupdate/ReactNativeFastupdatePackage.kt
```

这里做了三件事：

1. 加载 native library：

```kotlin
SoLoader.loadLibrary("cxx-react-native-fastupdate")
```

2. 初始化数据目录：

```kotlin
nativeSetDataPath(reactContext.filesDir.absolutePath)
```

3. 从 app 的 `AndroidManifest.xml` 读取更新服务地址，并传给 native：

```kotlin
nativeSetUpdateDomain(readUpdateDomain(reactContext))
```

Manifest 里的配置示例：

```xml
<meta-data
  android:name="rs.craby.reactnativefastupdate.UPDATE_DOMAIN"
  android:value="http://172.27.64.196:8787" />
```

### JNI 入口

文件：

```text
packages/react-native-fastupdate/android/src/main/jni/OnLoad.cpp
```

`JNI_OnLoad` 会把 C++ TurboModule 注册给 React Native：

```cpp
facebook::react::registerCxxModuleToGlobalModuleMap(
  CxxReactNativeFastupdateModule::kModuleName,
  [](std::shared_ptr<facebook::react::CallInvoker> jsInvoker) {
    return std::make_shared<CxxReactNativeFastupdateModule>(jsInvoker);
  });
```

同时这里实现了 Kotlin 调用的 JNI 方法：

```cpp
nativeSetDataPath(...)
nativeSetUpdateDomain(...)
```

这两个方法会把 Kotlin 传进来的值保存到 C++ 静态变量里。

### C++ TurboModule

文件：

```text
packages/react-native-fastupdate/cpp/CxxReactNativeFastupdateModule.cpp
```

这里创建 Rust module：

```cpp
module_ = std::shared_ptr<bridging::ReactNativeFastupdate>(
  bridging::createReactNativeFastupdate(
    reinterpret_cast<uintptr_t>(this),
    rust::Str(dataPath.data(), dataPath.size())
  ).into_raw(),
  ...
);
```

如果 Android 初始化时传入了 `updateDomain`，这里会自动调用 Rust 的 `setup`：

```cpp
bridging::UpdateSetting setting;
setting.domain = rust::String(updateDomain);
bridging::setup(*module_, setting);
```

JS 调用的方法也在这里映射：

```cpp
methodMap_["checkUpdate"] = MethodMetadata{0, &CxxReactNativeFastupdateModule::checkUpdate};
methodMap_["downloadUpdate"] = MethodMetadata{1, &CxxReactNativeFastupdateModule::downloadUpdate};
methodMap_["setup"] = MethodMetadata{1, &CxxReactNativeFastupdateModule::setup};
```

### cxx bridge

文件：

```text
packages/react-native-fastupdate/crates/lib/src/ffi.rs
```

这里声明 C++ 可以调用哪些 Rust 方法：

```rust
extern "Rust" {
    type ReactNativeFastupdate;

    #[cxx_name = "checkUpdate"]
    fn react_native_fastupdate_check_update(it_: &mut ReactNativeFastupdate) -> Result<UpdateInfo>;

    #[cxx_name = "downloadUpdate"]
    fn react_native_fastupdate_download_update(
        it_: &mut ReactNativeFastupdate,
        info: UpdateInfo,
    ) -> Result<String>;

    #[cxx_name = "setup"]
    fn react_native_fastupdate_setup(
        it_: &mut ReactNativeFastupdate,
        setting: UpdateSetting,
    ) -> Result<()>;
}
```

这个文件由 Craby 生成，一般不要手动改。改 TS spec 后应该运行：

```bash
pnpm --filter react-native-fastupdate exec craby codegen
```

### Rust 实现

文件：

```text
packages/react-native-fastupdate/crates/lib/src/react_native_fastupdate_impl.rs
```

真正的业务逻辑在这里：

```rust
fn check_update(&mut self) -> Promise<UpdateInfo>
fn download_update(&mut self, info: UpdateInfo) -> Promise<String>
fn setup(&mut self, setting: UpdateSetting) -> Void
```

当前实现里：

- `setup` 保存更新服务配置
- `check_update` 请求后端 `/updates/check`
- `download_update` 下载 bundle 到 Android 沙盒目录，并返回真实文件路径

## 如何新增一个 Rust 方法

1. 修改 TypeScript spec：

```text
packages/react-native-fastupdate/src/NativeReactNativeFastupdate.ts
```

例如新增：

```ts
getVersion(): Promise<string>;
```

2. 重新生成 bridge：

```bash
pnpm --filter react-native-fastupdate exec craby codegen
```

3. 在 Rust 里实现方法：

```text
packages/react-native-fastupdate/crates/lib/src/react_native_fastupdate_impl.rs
```

4. 构建 native 产物：

```bash
pnpm build
```

5. 重新构建 Android app。

只刷新 Metro bundle 不会更新 Rust 代码，因为 Rust 已经编译进 native library。

## 注意事项

- Android 不能直接调用 Rust 源码，只能调用 Rust 编译后的 native library。
- 改 Rust/C++/Kotlin 后需要重新编译 Android。
- 改 JS/TS 通常只需要 Metro 刷新，但如果 TS spec 变了，需要重新 codegen 和 native build。
- `ReactNativeFastupdatePackage` 初始化时可以传 native 配置，但 JS 仍然可以调用 `setup` 覆盖配置。
