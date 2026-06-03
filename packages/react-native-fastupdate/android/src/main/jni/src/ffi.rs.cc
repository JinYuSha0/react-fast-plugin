#include "CrabySignals.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <new>
#include <string>
#include <type_traits>
#include <utility>
#if __cplusplus >= 201703L
#include <string_view>
#endif

#ifdef __GNUC__
#pragma GCC diagnostic ignored "-Wmissing-declarations"
#pragma GCC diagnostic ignored "-Wshadow"
#ifdef __clang__
#pragma clang diagnostic ignored "-Wdollar-in-identifier-extension"
#endif // __clang__
#endif // __GNUC__

namespace rust {
inline namespace cxxbridge1 {
// #include "rust/cxx.h"

struct unsafe_bitcopy_t;

namespace {
template <typename T>
class impl;
} // namespace

#ifndef CXXBRIDGE1_RUST_STRING
#define CXXBRIDGE1_RUST_STRING
class String final {
public:
  String() noexcept;
  String(const String &) noexcept;
  String(String &&) noexcept;
  ~String() noexcept;

  String(const std::string &);
  String(const char *);
  String(const char *, std::size_t);
  String(const char16_t *);
  String(const char16_t *, std::size_t);
#ifdef __cpp_char8_t
  String(const char8_t *s);
  String(const char8_t *s, std::size_t len);
#endif

  static String lossy(const std::string &) noexcept;
  static String lossy(const char *) noexcept;
  static String lossy(const char *, std::size_t) noexcept;
  static String lossy(const char16_t *) noexcept;
  static String lossy(const char16_t *, std::size_t) noexcept;

  String &operator=(const String &) & noexcept;
  String &operator=(String &&) & noexcept;

  explicit operator std::string() const;

  const char *data() const noexcept;
  std::size_t size() const noexcept;
  std::size_t length() const noexcept;
  bool empty() const noexcept;

  const char *c_str() noexcept;

  std::size_t capacity() const noexcept;
  void reserve(size_t new_cap) noexcept;

  using iterator = char *;
  iterator begin() noexcept;
  iterator end() noexcept;

  using const_iterator = const char *;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  bool operator==(const String &) const noexcept;
  bool operator!=(const String &) const noexcept;
  bool operator<(const String &) const noexcept;
  bool operator<=(const String &) const noexcept;
  bool operator>(const String &) const noexcept;
  bool operator>=(const String &) const noexcept;

  void swap(String &) noexcept;

  String(unsafe_bitcopy_t, const String &) noexcept;

private:
  struct lossy_t;
  String(lossy_t, const char *, std::size_t) noexcept;
  String(lossy_t, const char16_t *, std::size_t) noexcept;
  friend void swap(String &lhs, String &rhs) noexcept { lhs.swap(rhs); }

  std::array<std::uintptr_t, 3> repr;
};
#endif // CXXBRIDGE1_RUST_STRING

#ifndef CXXBRIDGE1_RUST_STR
#define CXXBRIDGE1_RUST_STR
class Str final {
public:
  Str() noexcept;
  Str(const String &) noexcept;
  Str(const std::string &);
  Str(const char *);
  Str(const char *, std::size_t);

  Str &operator=(const Str &) & noexcept = default;

  explicit operator std::string() const;
#if __cplusplus >= 201703L
  explicit operator std::string_view() const;
#endif

  const char *data() const noexcept;
  std::size_t size() const noexcept;
  std::size_t length() const noexcept;
  bool empty() const noexcept;

  Str(const Str &) noexcept = default;
  ~Str() noexcept = default;

  using iterator = const char *;
  using const_iterator = const char *;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  bool operator==(const Str &) const noexcept;
  bool operator!=(const Str &) const noexcept;
  bool operator<(const Str &) const noexcept;
  bool operator<=(const Str &) const noexcept;
  bool operator>(const Str &) const noexcept;
  bool operator>=(const Str &) const noexcept;

  void swap(Str &) noexcept;

private:
  class uninit;
  Str(uninit) noexcept;
  friend impl<Str>;

  std::array<std::uintptr_t, 2> repr;
};
#endif // CXXBRIDGE1_RUST_STR

#ifndef CXXBRIDGE1_RUST_BOX
#define CXXBRIDGE1_RUST_BOX
template <typename T>
class Box final {
public:
  using element_type = T;
  using const_pointer =
      typename std::add_pointer<typename std::add_const<T>::type>::type;
  using pointer = typename std::add_pointer<T>::type;

  Box() = delete;
  Box(Box &&) noexcept;
  ~Box() noexcept;

  explicit Box(const T &);
  explicit Box(T &&);

  Box &operator=(Box &&) & noexcept;

  const T *operator->() const noexcept;
  const T &operator*() const noexcept;
  T *operator->() noexcept;
  T &operator*() noexcept;

  template <typename... Fields>
  static Box in_place(Fields &&...);

  void swap(Box &) noexcept;

  static Box from_raw(T *) noexcept;

  T *into_raw() noexcept;

  /* Deprecated */ using value_type = element_type;

private:
  class uninit;
  class allocation;
  Box(uninit) noexcept;
  void drop() noexcept;

  friend void swap(Box &lhs, Box &rhs) noexcept { lhs.swap(rhs); }

  T *ptr;
};

template <typename T>
class Box<T>::uninit {};

template <typename T>
class Box<T>::allocation {
  static T *alloc() noexcept;
  static void dealloc(T *) noexcept;

public:
  allocation() noexcept : ptr(alloc()) {}
  ~allocation() noexcept {
    if (this->ptr) {
      dealloc(this->ptr);
    }
  }
  T *ptr;
};

template <typename T>
Box<T>::Box(Box &&other) noexcept : ptr(other.ptr) {
  other.ptr = nullptr;
}

template <typename T>
Box<T>::Box(const T &val) {
  allocation alloc;
  ::new (alloc.ptr) T(val);
  this->ptr = alloc.ptr;
  alloc.ptr = nullptr;
}

template <typename T>
Box<T>::Box(T &&val) {
  allocation alloc;
  ::new (alloc.ptr) T(std::move(val));
  this->ptr = alloc.ptr;
  alloc.ptr = nullptr;
}

template <typename T>
Box<T>::~Box() noexcept {
  if (this->ptr) {
    this->drop();
  }
}

template <typename T>
Box<T> &Box<T>::operator=(Box &&other) & noexcept {
  if (this->ptr) {
    this->drop();
  }
  this->ptr = other.ptr;
  other.ptr = nullptr;
  return *this;
}

template <typename T>
const T *Box<T>::operator->() const noexcept {
  return this->ptr;
}

template <typename T>
const T &Box<T>::operator*() const noexcept {
  return *this->ptr;
}

template <typename T>
T *Box<T>::operator->() noexcept {
  return this->ptr;
}

template <typename T>
T &Box<T>::operator*() noexcept {
  return *this->ptr;
}

template <typename T>
template <typename... Fields>
Box<T> Box<T>::in_place(Fields &&...fields) {
  allocation alloc;
  auto ptr = alloc.ptr;
  ::new (ptr) T{std::forward<Fields>(fields)...};
  alloc.ptr = nullptr;
  return from_raw(ptr);
}

template <typename T>
void Box<T>::swap(Box &rhs) noexcept {
  using std::swap;
  swap(this->ptr, rhs.ptr);
}

template <typename T>
Box<T> Box<T>::from_raw(T *raw) noexcept {
  Box box = uninit{};
  box.ptr = raw;
  return box;
}

template <typename T>
T *Box<T>::into_raw() noexcept {
  T *raw = this->ptr;
  this->ptr = nullptr;
  return raw;
}

template <typename T>
Box<T>::Box(uninit) noexcept {}
#endif // CXXBRIDGE1_RUST_BOX

#ifndef CXXBRIDGE1_RUST_ERROR
#define CXXBRIDGE1_RUST_ERROR
class Error final : public std::exception {
public:
  Error(const Error &);
  Error(Error &&) noexcept;
  ~Error() noexcept override;

  Error &operator=(const Error &) &;
  Error &operator=(Error &&) & noexcept;

  const char *what() const noexcept override;

private:
  Error() noexcept = default;
  friend impl<Error>;
  const char *msg;
  std::size_t len;
};
#endif // CXXBRIDGE1_RUST_ERROR

#ifndef CXXBRIDGE1_RUST_OPAQUE
#define CXXBRIDGE1_RUST_OPAQUE
class Opaque {
public:
  Opaque() = delete;
  Opaque(const Opaque &) = delete;
  ~Opaque() = delete;
};
#endif // CXXBRIDGE1_RUST_OPAQUE

#ifndef CXXBRIDGE1_IS_COMPLETE
#define CXXBRIDGE1_IS_COMPLETE
namespace detail {
namespace {
template <typename T, typename = std::size_t>
struct is_complete : std::false_type {};
template <typename T>
struct is_complete<T, decltype(sizeof(T))> : std::true_type {};
} // namespace
} // namespace detail
#endif // CXXBRIDGE1_IS_COMPLETE

#ifndef CXXBRIDGE1_LAYOUT
#define CXXBRIDGE1_LAYOUT
class layout {
  template <typename T>
  friend std::size_t size_of();
  template <typename T>
  friend std::size_t align_of();
  template <typename T>
  static typename std::enable_if<std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_size_of() {
    return T::layout::size();
  }
  template <typename T>
  static typename std::enable_if<!std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_size_of() {
    return sizeof(T);
  }
  template <typename T>
  static
      typename std::enable_if<detail::is_complete<T>::value, std::size_t>::type
      size_of() {
    return do_size_of<T>();
  }
  template <typename T>
  static typename std::enable_if<std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_align_of() {
    return T::layout::align();
  }
  template <typename T>
  static typename std::enable_if<!std::is_base_of<Opaque, T>::value,
                                 std::size_t>::type
  do_align_of() {
    return alignof(T);
  }
  template <typename T>
  static
      typename std::enable_if<detail::is_complete<T>::value, std::size_t>::type
      align_of() {
    return do_align_of<T>();
  }
};

template <typename T>
std::size_t size_of() {
  return layout::size_of<T>();
}

template <typename T>
std::size_t align_of() {
  return layout::align_of<T>();
}
#endif // CXXBRIDGE1_LAYOUT

namespace repr {
struct PtrLen final {
  void *ptr;
  ::std::size_t len;
};
} // namespace repr

namespace detail {
template <typename T, typename = void *>
struct operator_new {
  void *operator()(::std::size_t sz) { return ::operator new(sz); }
};

template <typename T>
struct operator_new<T, decltype(T::operator new(sizeof(T)))> {
  void *operator()(::std::size_t sz) { return T::operator new(sz); }
};
} // namespace detail

template <typename T>
union ManuallyDrop {
  T value;
  ManuallyDrop(T &&value) : value(::std::move(value)) {}
  ~ManuallyDrop() {}
};

template <typename T>
union MaybeUninit {
  T value;
  void *operator new(::std::size_t sz) { return detail::operator_new<T>{}(sz); }
  MaybeUninit() {}
  ~MaybeUninit() {}
};

namespace {
template <>
class impl<Error> final {
public:
  static Error error(repr::PtrLen repr) noexcept {
    Error error;
    error.msg = static_cast<char const *>(repr.ptr);
    error.len = repr.len;
    return error;
  }
};
} // namespace
} // namespace cxxbridge1
} // namespace rust

#if __cplusplus >= 201402L
#define CXX_DEFAULT_VALUE(value) = value
#else
#define CXX_DEFAULT_VALUE(value)
#endif

namespace craby {
  namespace reactnativefastupdate {
    namespace bridging {
      struct ModuleError;
      struct UpdateInfo;
      struct ProgressEvent;
      struct UpdateSetting;
      struct ReactNativeFastupdate;
      struct ReactNativeFastupdateSignal;
    }
    namespace signals {
      using SignalManager = ::craby::reactnativefastupdate::signals::SignalManager;
    }
  }
}

namespace craby {
namespace reactnativefastupdate {
namespace bridging {
#ifndef CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ModuleError
#define CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ModuleError
struct ModuleError final {
  ::rust::String reason;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ModuleError

#ifndef CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$UpdateInfo
#define CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$UpdateInfo
struct UpdateInfo final {
  ::rust::String download_url;
  double download_size CXX_DEFAULT_VALUE(0);
  ::rust::String version;
  bool force CXX_DEFAULT_VALUE(false);

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$UpdateInfo

#ifndef CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ProgressEvent
#define CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ProgressEvent
struct ProgressEvent final {
  double progress CXX_DEFAULT_VALUE(0);

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ProgressEvent

#ifndef CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$UpdateSetting
#define CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$UpdateSetting
struct UpdateSetting final {
  ::rust::String domain;

  using IsRelocatable = ::std::true_type;
};
#endif // CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$UpdateSetting

#ifndef CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ReactNativeFastupdate
#define CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ReactNativeFastupdate
struct ReactNativeFastupdate final : public ::rust::Opaque {
  ~ReactNativeFastupdate() = delete;

private:
  friend ::rust::layout;
  struct layout {
    static ::std::size_t size() noexcept;
    static ::std::size_t align() noexcept;
  };
};
#endif // CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ReactNativeFastupdate

#ifndef CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ReactNativeFastupdateSignal
#define CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ReactNativeFastupdateSignal
struct ReactNativeFastupdateSignal final : public ::rust::Opaque {
  ~ReactNativeFastupdateSignal() = delete;

private:
  friend ::rust::layout;
  struct layout {
    static ::std::size_t size() noexcept;
    static ::std::size_t align() noexcept;
  };
};
#endif // CXXBRIDGE1_STRUCT_craby$reactnativefastupdate$bridging$ReactNativeFastupdateSignal

extern "C" {
::std::size_t craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdate$operator$sizeof() noexcept;
::std::size_t craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdate$operator$alignof() noexcept;

::craby::reactnativefastupdate::bridging::ReactNativeFastupdate *craby$reactnativefastupdate$bridging$cxxbridge1$190$create_react_native_fastupdate(::std::size_t id, ::rust::Str data_path) noexcept;

::rust::repr::PtrLen craby$reactnativefastupdate$bridging$cxxbridge1$190$react_native_fastupdate_check_update(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate &it_, ::craby::reactnativefastupdate::bridging::UpdateInfo *return$) noexcept;

::rust::repr::PtrLen craby$reactnativefastupdate$bridging$cxxbridge1$190$react_native_fastupdate_download_update(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate &it_, ::craby::reactnativefastupdate::bridging::UpdateInfo *info, ::rust::String *return$) noexcept;

::rust::repr::PtrLen craby$reactnativefastupdate$bridging$cxxbridge1$190$react_native_fastupdate_setup(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate &it_, ::craby::reactnativefastupdate::bridging::UpdateSetting *setting) noexcept;
::std::size_t craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdateSignal$operator$sizeof() noexcept;
::std::size_t craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdateSignal$operator$alignof() noexcept;

void craby$reactnativefastupdate$bridging$cxxbridge1$190$get_on_download_failed_payload(::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal const &s, ::craby::reactnativefastupdate::bridging::ModuleError *return$) noexcept;

void craby$reactnativefastupdate$bridging$cxxbridge1$190$get_on_download_progress_payload(::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal const &s, ::craby::reactnativefastupdate::bridging::ProgressEvent *return$) noexcept;

void craby$reactnativefastupdate$bridging$cxxbridge1$190$drop_signal(::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal *signal) noexcept;
} // extern "C"
} // namespace bridging

namespace signals {
extern "C" {
void craby$reactnativefastupdate$signals$cxxbridge1$190$SignalManager$emit(::craby::reactnativefastupdate::signals::SignalManager const &self, ::std::size_t id, ::rust::Str name, ::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal *signal) noexcept {
  void (::craby::reactnativefastupdate::signals::SignalManager::*emit$)(::std::size_t, ::rust::Str, ::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal *) const = &::craby::reactnativefastupdate::signals::SignalManager::emit;
  (self.*emit$)(id, name, signal);
}

::craby::reactnativefastupdate::signals::SignalManager const *craby$reactnativefastupdate$signals$cxxbridge1$190$get_signal_manager() noexcept {
  ::craby::reactnativefastupdate::signals::SignalManager const &(*get_signal_manager$)() = ::craby::reactnativefastupdate::signals::getSignalManager;
  return &get_signal_manager$();
}
} // extern "C"
} // namespace signals

namespace bridging {
::std::size_t ReactNativeFastupdate::layout::size() noexcept {
  return craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdate$operator$sizeof();
}

::std::size_t ReactNativeFastupdate::layout::align() noexcept {
  return craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdate$operator$alignof();
}

::rust::Box<::craby::reactnativefastupdate::bridging::ReactNativeFastupdate> createReactNativeFastupdate(::std::size_t id, ::rust::Str data_path) noexcept {
  return ::rust::Box<::craby::reactnativefastupdate::bridging::ReactNativeFastupdate>::from_raw(craby$reactnativefastupdate$bridging$cxxbridge1$190$create_react_native_fastupdate(id, data_path));
}

::craby::reactnativefastupdate::bridging::UpdateInfo checkUpdate(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate &it_) {
  ::rust::MaybeUninit<::craby::reactnativefastupdate::bridging::UpdateInfo> return$;
  ::rust::repr::PtrLen error$ = craby$reactnativefastupdate$bridging$cxxbridge1$190$react_native_fastupdate_check_update(it_, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

::rust::String downloadUpdate(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate &it_, ::craby::reactnativefastupdate::bridging::UpdateInfo info) {
  ::rust::ManuallyDrop<::craby::reactnativefastupdate::bridging::UpdateInfo> info$(::std::move(info));
  ::rust::MaybeUninit<::rust::String> return$;
  ::rust::repr::PtrLen error$ = craby$reactnativefastupdate$bridging$cxxbridge1$190$react_native_fastupdate_download_update(it_, &info$.value, &return$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
  return ::std::move(return$.value);
}

void setup(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate &it_, ::craby::reactnativefastupdate::bridging::UpdateSetting setting) {
  ::rust::ManuallyDrop<::craby::reactnativefastupdate::bridging::UpdateSetting> setting$(::std::move(setting));
  ::rust::repr::PtrLen error$ = craby$reactnativefastupdate$bridging$cxxbridge1$190$react_native_fastupdate_setup(it_, &setting$.value);
  if (error$.ptr) {
    throw ::rust::impl<::rust::Error>::error(error$);
  }
}

::std::size_t ReactNativeFastupdateSignal::layout::size() noexcept {
  return craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdateSignal$operator$sizeof();
}

::std::size_t ReactNativeFastupdateSignal::layout::align() noexcept {
  return craby$reactnativefastupdate$bridging$cxxbridge1$190$ReactNativeFastupdateSignal$operator$alignof();
}

::craby::reactnativefastupdate::bridging::ModuleError get_on_download_failed_payload(::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal const &s) noexcept {
  ::rust::MaybeUninit<::craby::reactnativefastupdate::bridging::ModuleError> return$;
  craby$reactnativefastupdate$bridging$cxxbridge1$190$get_on_download_failed_payload(s, &return$.value);
  return ::std::move(return$.value);
}

::craby::reactnativefastupdate::bridging::ProgressEvent get_on_download_progress_payload(::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal const &s) noexcept {
  ::rust::MaybeUninit<::craby::reactnativefastupdate::bridging::ProgressEvent> return$;
  craby$reactnativefastupdate$bridging$cxxbridge1$190$get_on_download_progress_payload(s, &return$.value);
  return ::std::move(return$.value);
}

void drop_signal(::craby::reactnativefastupdate::bridging::ReactNativeFastupdateSignal *signal) noexcept {
  craby$reactnativefastupdate$bridging$cxxbridge1$190$drop_signal(signal);
}
} // namespace bridging
} // namespace reactnativefastupdate
} // namespace craby

extern "C" {
::craby::reactnativefastupdate::bridging::ReactNativeFastupdate *cxxbridge1$box$craby$reactnativefastupdate$bridging$ReactNativeFastupdate$alloc() noexcept;
void cxxbridge1$box$craby$reactnativefastupdate$bridging$ReactNativeFastupdate$dealloc(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate *) noexcept;
void cxxbridge1$box$craby$reactnativefastupdate$bridging$ReactNativeFastupdate$drop(::rust::Box<::craby::reactnativefastupdate::bridging::ReactNativeFastupdate> *ptr) noexcept;
} // extern "C"

namespace rust {
inline namespace cxxbridge1 {
template <>
::craby::reactnativefastupdate::bridging::ReactNativeFastupdate *Box<::craby::reactnativefastupdate::bridging::ReactNativeFastupdate>::allocation::alloc() noexcept {
  return cxxbridge1$box$craby$reactnativefastupdate$bridging$ReactNativeFastupdate$alloc();
}
template <>
void Box<::craby::reactnativefastupdate::bridging::ReactNativeFastupdate>::allocation::dealloc(::craby::reactnativefastupdate::bridging::ReactNativeFastupdate *ptr) noexcept {
  cxxbridge1$box$craby$reactnativefastupdate$bridging$ReactNativeFastupdate$dealloc(ptr);
}
template <>
void Box<::craby::reactnativefastupdate::bridging::ReactNativeFastupdate>::drop() noexcept {
  cxxbridge1$box$craby$reactnativefastupdate$bridging$ReactNativeFastupdate$drop(this);
}
} // namespace cxxbridge1
} // namespace rust
