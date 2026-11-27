# 跨平台部署说明（Qt 6.8.3）

## 先区分库安装与应用部署

**库安装**负责安装库本身、公共头文件、CMake package、QML 模块文件及需要的 plugin。

**应用部署**负责最终可执行程序运行所需的 Qt 库、平台插件、QML imports、第三方动态库及资源。

两者不是同一个步骤。`qt_generate_deploy_qml_app_script()` 面向最终 QML 应用程序部署，不应被当作共享库安装规则的替代品。

## Windows

需要检查：

- `.dll` 安装到可执行程序可搜索的位置，通常为应用目录或 PATH 中目录。
- 对应导入 `.lib` 安装到开发包的 `ARCHIVE` 目录。
- QML plugin 的 `.dll` 安装到正确模块目录。
- Qt DLL、平台插件和 QML imports 由最终应用部署流程处理。
- Debug/Release 的 Qt 构建配置必须匹配；不要混用不同 Qt 套件。
- 验证运行时依赖，可使用平台工具检查 DLL 依赖。

## Linux

需要检查：

- `.so` 安装目录和动态链接器搜索路径。
- 通过 RPATH/RUNPATH、系统安装路径或部署脚本解决运行时依赖。
- QML import 根目录包含 URI 对应模块路径。
- plugin 及其依赖 `.so` 能被动态加载。
- 不要把构建机绝对路径写入可分发包。

## macOS

需要检查：

- `.dylib` 的 install name 和依赖路径。
- 应用 bundle 内 frameworks、plugins、QML imports 的位置。
- plugin 与 backing library 的依赖关系。
- 签名、公证和 bundle 结构（若目标产品需要）。

## Qt 6.8 应用部署工具

对于最终 QML 应用，可评估 Qt 6.8 提供的 `qt_generate_deploy_qml_app_script()`，并按官方 Qt 6.8 文档在应用 target 上生成和执行部署脚本。该机制应在最终应用工程中使用。

不要未经验证直接复制不同平台的部署脚本。Windows、Linux、macOS 的部署工具、可执行文件位置和安装布局有差异。

## QML import path

可在应用中显式设置：

```cpp
engine.addImportPath("/path/to/qml");
```

其中路径应指向包含 `com/` 目录的 QML import 根目录，而不是直接指向 `com/example/mylib`。生产环境应使用相对应用目录、安装前缀或平台适配路径，避免硬编码开发机路径。
