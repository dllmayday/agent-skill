# 构建、安装与独立消费验证

## 验证原则

原工程构建成功不等于安装包可用。必须使用独立 build 目录和独立消费者验证安装结果。

## 推荐流程

假设安装前缀为 `/tmp/MyQmlLib-install`（Windows 可替换为独立目录）。

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.8.3/<kit>
cmake --build build --config Release
cmake --install build --config Release --prefix /tmp/MyQmlLib-install
```

检查安装树至少包含：

- 公共头文件；
- 动态库及平台对应导入库；
- `lib/cmake/MyQmlLib/` 下 Config、ConfigVersion、Targets 文件；
- 若支持纯 QML import，包含对应模块目录、qmldir、plugin 和所需元数据/资源。

## C++ 独立消费者

消费者工程只使用安装前缀：

```bash
cmake -S tests/cpp-consumer -B build-cpp-consumer \
  -DCMAKE_PREFIX_PATH="/tmp/MyQmlLib-install;/path/to/Qt/6.8.3/<kit>"
cmake --build build-cpp-consumer
```

验证：

- `find_package(MyQmlLib CONFIG REQUIRED)` 成功。
- `MyQmlLib::MyQmlLib` 目标存在。
- `#include <MyQmlLib/MyService.h>` 成功。
- 链接和运行成功。
- 不依赖原始源码目录。

## QML 独立消费者

使用一个独立 Qt Quick/QML 应用，配置 QML import 根目录，然后执行 `import <URI> <VERSION>`。验证 plugin 的实际加载及其依赖。

可在应用中使用 `QQmlEngine::addImportPath()` 设置安装模块根目录。不要只通过 IDE 的源码目录 import path 测试。

## 平台验证矩阵

| 平台 | 必测内容 |
|---|---|
| Windows | DLL、导入 LIB、plugin DLL、运行时 DLL 搜索路径 |
| Linux | SO、RPATH/RUNPATH、plugin 依赖、QML import path |
| macOS | dylib install name、bundle/plugin 布局、依赖路径 |

## 最终报告

输出 Qt 版本、CMake 版本、编译器、构建配置、平台/架构、安装前缀、C++ 消费测试结果、QML import 测试结果和未验证项目。未实际执行的测试必须标记为“未验证”，不能声称通过。
