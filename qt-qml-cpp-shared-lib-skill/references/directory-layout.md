# 推荐目录结构

示例包名/目标名为 `MyQmlLib`，QML URI 为 `com.example.mylib`。包名、CMake target 和 QML URI 是三个独立标识，应显式配置。

```text
MyQmlLib/
├── CMakeLists.txt
├── cmake/
│   └── MyQmlLibConfig.cmake.in
├── include/
│   └── MyQmlLib/
│       ├── MyQmlLibGlobal.h
│       ├── MyService.h
│       └── MyPublicType.h
├── com/
│   └── example/
│       └── mylib/
│           ├── CMakeLists.txt
│           ├── MyQmlType.h
│           ├── MyQmlType.cpp
│           ├── MyService.cpp
│           └── qml/
│               ├── MyComponent.qml
│               └── AnotherItem.qml
└── tests/
    ├── cpp-consumer/
    └── qml-consumer/
```

## 目录职责

- `include/MyQmlLib/`：唯一稳定的公共 C++ 头文件入口。
- `com/example/mylib/`：QML 模块实现、QML 注册类型及私有实现。
- `cmake/`：安装包 Config 模板。
- `tests/`：独立消费工程，不应依赖库源码目录中的私有头文件。

## 类型放置规则

| 类型 | 头文件位置 | 是否导出 | 是否注册到 QML |
|---|---|---:|---:|
| 仅供 C++ 消费的公共类 | `include/` | 是 | 否 |
| 仅供 QML 使用的类型 | 模块源码目录 | 通常否 | 是 |
| C++ 与 QML 共用的类型 | `include/` | 是 | 是 |
| 内部辅助类 | 模块源码目录 | 否 | 通常否 |

## QML URI 与目录映射

`URI com.example.mylib` 通常映射为 `com/example/mylib` 的模块路径，但最终资源路径、插件路径和安装路径还受 `RESOURCE_PREFIX`、`OUTPUT_DIRECTORY`、`IMPORT_PATH`、`qt_add_qml_module()` 选项及 Qt 安装布局影响。不要仅凭 URI 推断最终安装目录；使用 `qt_query_qml_module()` 和实际构建产物核对。

## 子目录 CMake

可以在顶层 `CMakeLists.txt` 中通过 `add_subdirectory(com/example/mylib)` 添加模块目标。模块目标的源码清单和 include 路径应使用明确的源目录变量，避免将 `${PROJECT_SOURCE_DIR}` 错用于多层子工程或 FetchContent 场景。
