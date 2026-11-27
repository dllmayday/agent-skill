# CMake 构建、安装与导出（Qt 6.8.3）

## 顶层工程

参考 `assets/CMakeLists.root.txt`。顶层负责查找 Qt、设置 C++ 标准和添加 QML 模块子目录。

## QML backing library

参考 `assets/CMakeLists.lib.txt`。核心原则：

- 使用 `qt_add_qml_module(<target> ... SHARED ...)` 创建模块 backing target。
- 公共头文件通过 BUILD/INSTALL interface 暴露。
- 公共 API 所需 Qt 模块设置为 `PUBLIC`。
- 仅实现需要的 Qt 模块设置为 `PRIVATE`。
- `include(GNUInstallDirs)` 应在使用 `CMAKE_INSTALL_INCLUDEDIR` 等变量之前执行。
- `SOURCES` 中列出需要由 AUTOMOC 处理的 QObject/QML 类型头文件和实现文件。

注意：`qt_add_qml_module()` 的 `SOURCES` 是相对于调用目录/指定路径组织的。模板路径必须按真实工程目录调整，不能照抄后假设路径正确。

## 安装导出

安装包通常至少包括：

1. backing library；
2. 公共头文件目录；
3. `MyQmlLibTargets.cmake`；
4. `MyQmlLibConfig.cmake`；
5. `MyQmlLibConfigVersion.cmake`。

共享库安装示例：

```cmake
install(TARGETS MyQmlLib
    EXPORT MyQmlLibTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    INCLUDES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)
```

`ARCHIVE` 对 Windows 导入库尤其重要。若需要在 Windows 安装 DLL，`RUNTIME` 也必须设置。

## 导出目标

```cmake
install(EXPORT MyQmlLibTargets
    FILE MyQmlLibTargets.cmake
    NAMESPACE MyQmlLib::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/MyQmlLib"
)
```

Config 模板必须先 `find_dependency()` 找到导出目标所引用的依赖，再 include Targets 文件。不要把只在 PRIVATE 实现中使用、且没有出现在导出接口中的依赖无条件加入 Config。

## Config 文件

参考 `assets/MyLibConfig.cmake.in.txt`。如果公共接口链接 `Qt6::Core`，Config 至少查找 Qt Core；若公共接口还链接 `Qt6::Qml`、`Qt6::Quick` 或第三方 imported target，也必须找到对应依赖。

建议使用 `configure_package_config_file()` 和 `write_basic_package_version_file()` 生成可重定位 package config。避免把构建机绝对路径写入安装 Config。

## Plugin 与 QML 文件

QML 模块的 plugin、qmldir、typeinfo 和 QML 资源安装不是普通 C++ Targets export 自动解决的。按 `references/plugin-installation.md` 单独处理，并验证实际安装布局。

## 版本兼容

`find_package(Qt6 6.8.3 REQUIRED ...)` 表示要求 Qt 版本不低于 6.8.3，并不锁定为精确版本。若项目要求严格使用同一补丁版本，应明确采用 `EXACT`，并接受消费者必须安装完全匹配版本的约束。
