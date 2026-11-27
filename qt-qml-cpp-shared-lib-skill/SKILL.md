---
name: qt-qml-cpp-shared-lib
description: 基于 Qt 6.8.3 和 CMake，将包含 QML 文件与 C++ 类的工程封装为可安装、可分发的共享库，同时提供 QML 模块和公共 C++ API。
version: 2.0.0
compatibility: Qt 6.8.3（基准版本）, CMake 3.21+, C++17
---

# Qt 6.8.3 QML + C++ 共享库工程化技能

## 目标

把 Qt 6.8.3 工程封装成可复用的共享库，提供两种独立消费方式：

1. C++：通过公共头文件和 CMake 导出目标链接 backing library。
2. QML：通过 `import <URI> <VERSION>` 加载 QML 类型、组件及可选 plugin。

本 Skill 的基准环境是 Qt 6.8.3。除非用户明确要求，不要引入仅在 Qt 6.9+ 或更高版本提供的 API。

## 适用场景

- 将 QML 模块构建为 `.dll`、`.so` 或 `.dylib`。
- 库中的 C++ 类需要被其他 C++ 工程直接包含和调用。
- 同一组 C++ 类型既供 QML 使用，也供 C++ API 使用。
- 需要生成可通过 `find_package()` 消费的安装包。
- 需要分别验证 C++ 链接和 QML `import`。

## 硬性规则

1. QML backing library 必须使用 `qt_add_qml_module(... SHARED ...)` 创建；不得用普通 `add_library()` 替代 QML 模块目标。
2. 公共 C++ 头文件统一放在 `include/<PackageName>/`；消费方不得包含模块源码目录中的内部头文件。
3. 每个共享库使用独立、全大写的导出宏，例如 `MYQMLLIB_LIBRARY` 和 `MYQMLLIB_EXPORT`。构建库本身时用 `PRIVATE` 定义 `*_LIBRARY`。
4. 公开头文件中出现的 Qt 类型，其所属 Qt 模块必须通过 `PUBLIC` 依赖传播。
5. `find_package()` Config 文件必须为导出目标所需的外部依赖调用 `find_dependency()`。
6. Windows 安装共享库时必须考虑 `RUNTIME`（DLL）和 `ARCHIVE`（导入 LIB）目的地。
7. backing library、QML plugin、qmldir、类型描述文件及 QML 资源是不同概念；必须按实际部署模式分别处理。
8. 不得硬编码 Qt 自动生成的 plugin target 名称、qmldir 路径或模块安装路径。优先使用 Qt 6.8 的 `qt_query_qml_module()` 查询。
9. 不得假设所有模块都需要独立 plugin：检查查询结果和目标结构；静态/动态、同进程直接链接和纯 QML 动态导入的部署方式不同。
10. 安装导出目标必须使用稳定的命名空间，例如 `MyQmlLib::`，并确保 BUILD/INSTALL include 路径正确。
11. 必须在独立构建目录中验证安装后的 C++ 消费方；不能只在原工程内 `add_subdirectory()` 成功就视为完成。
12. 必须区分“库安装”和“最终应用部署”。`qt_generate_deploy_qml_app_script()` 是应用部署机制，不是共享库安装规则的替代品。
13. 所有 Qt API、CMake 参数和部署方式必须以 Qt 6.8 文档及项目实际 Qt 6.8.3 安装为准；遇到不确定项先检查本机 Qt CMake 文档/命令帮助，不猜测。
14. 不得把 Qt 安装路径、编译器路径、架构或平台专属路径写死到可分发 Config 文件中。

## 工作流程

1. 阅读 `references/directory-layout.md`，确定包名、QML URI、版本和源码布局。
2. 阅读 `references/public-api-design.md`，划分公共 C++ API、QML 注册类型和内部实现。
3. 按 `assets/MyLibGlobal.h.txt` 创建独立导出宏，并检查宏大小写一致。
4. 阅读 `references/cmake-install-export.md`，生成 backing library、安装规则和 CMake package export。
5. 阅读 `references/plugin-installation.md`，查询并处理 QML plugin、qmldir 和 typeinfo。
6. 阅读 `references/versioning-and-dependencies.md`，配置 Qt 与第三方依赖传播。
7. 阅读 `references/consumer-patterns.md`，分别建立 C++ 和 QML 消费方式。
8. 阅读 `references/deployment.md`，确定最终应用的 QML import path 和平台运行时部署策略。
9. 按 `references/build-validation.md` 完成构建、安装、独立消费方和运行时测试。
10. 输出生成文件清单、构建命令、安装前缀、已验证平台及未验证事项。

## 默认工程约定

- Qt 基准版本：6.8.3。
- CMake 最低版本：3.21。
- C++ 标准：C++17。
- 默认构建：共享库。
- 默认公共头文件目录：`include/<PackageName>/`。
- 默认 CMake 导出命名空间：`<PackageName>::`。
- QML URI 与 CMake 目标名分别管理，不要假设二者相同。
- 默认不把 QML plugin target 作为 C++ 公共 API 暴露给消费者。

## 交付验收标准

必须分别报告以下结果：

- [ ] Qt 6.8.3 配置成功。
- [ ] backing library 构建成功。
- [ ] 导出宏在库内部编译时为 `Q_DECL_EXPORT`，消费者侧为 `Q_DECL_IMPORT`。
- [ ] 安装包含公共头文件、Targets、Config 和版本 Config。
- [ ] 独立 C++ 消费工程能够 `find_package()`、包含头文件并链接。
- [ ] QML 模块文件和 plugin（如需要）安装到可被 QML 引擎发现的位置。
- [ ] 独立 QML 消费工程能够成功 `import`。
- [ ] 最终应用的 Qt 运行时依赖和 QML import path 已验证。
- [ ] 已说明测试平台、编译器、Qt 安装及未覆盖平台。

## 参考文档

- `references/directory-layout.md`
- `references/export-macros.md`
- `references/cmake-install-export.md`
- `references/plugin-installation.md`
- `references/consumer-patterns.md`
- `references/deployment.md`
- `references/public-api-design.md`
- `references/versioning-and-dependencies.md`
- `references/build-validation.md`

## 模板资产

- `assets/CMakeLists.root.txt`
- `assets/CMakeLists.lib.txt`
- `assets/MyLibGlobal.h.txt`
- `assets/MyLibConfig.cmake.in.txt`
- `assets/PublicClass.h.txt`

## 使用时必须向用户确认或从工程中识别的信息

- 库目标名、包名、QML URI、模块版本。
- Qt 6.8.3 的实际安装路径和构建套件。
- 目标操作系统、CPU 架构及编译器。
- 是否要求纯 QML 动态导入。
- 公共 C++ API 使用到的 Qt 模块和第三方依赖。
- 是否需要安装导出、运行时部署或仅同工程链接。
