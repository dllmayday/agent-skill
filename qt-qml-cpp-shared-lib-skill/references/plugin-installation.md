# QML Plugin、qmldir 与模块安装（Qt 6.8.3）

## 先区分四类产物

- **Backing library**：由 `qt_add_qml_module(... SHARED ...)` 创建的模块库，承载注册类型和模块实现；可由 C++ 目标直接链接。
- **QML plugin**：供 QML 引擎动态加载的插件目标。Qt 可能为模块生成独立 plugin target；具体是否存在以及目标名称应查询。
- **qmldir**：描述 QML 模块、plugin 和类型信息的模块清单。
- **typeinfo/qmltypes**：供工具链和 IDE 使用的类型描述元数据；是否生成、文件名和安装要求应按实际模块产物确认。

C++ 应用直接链接 backing library 时，通常不需要再通过 QML 引擎动态加载同一模块的 plugin。纯 QML 动态导入时，则需要可发现的模块目录及所需 plugin/资源。

## 查询模块信息

Qt 6.8 提供 `qt_query_qml_module()`。在调用前确保目标已经由 `qt_add_qml_module()` 创建。

示意：

```cmake
qt_query_qml_module(MyQmlLib
    PLUGIN_TARGET myqml_plugin_target
    TARGET_PATH myqml_target_path
    QMLDIR myqml_qmldir
    TYPEINFO myqml_typeinfo
)
```

请以当前 Qt 6.8.3 安装附带的 `Qt6Qml/Qt6QmlMacros.cmake` 和 Qt 6.8 命令文档核对可用参数及变量输出行为。不同 Qt 版本的命令签名可能不同；若本机文档与示例不一致，以本机 Qt 6.8.3 为准。不要将上述变量名误认为固定的 Qt 全局变量，它们是调用者自定义的输出变量。

## Plugin 安装策略

不要把 plugin target 名称写死为 `<Target>plugin`。先通过 `qt_query_qml_module()` 获取目标，再判断目标是否存在、是否与 backing target 相同，以及是否为可安装目标。

安装目标时需处理平台差异：

```cmake
install(TARGETS "${myqml_plugin_target}"
    LIBRARY DESTINATION "${qml_module_install_dir}"
    RUNTIME DESTINATION "${qml_module_install_dir}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)
```

这只是跨平台目的地示意。是否安装 `ARCHIVE`、plugin 是否需要独立安装、以及目标是否已经被其他安装规则覆盖，都应结合目标类型和 Qt 生成布局判断。

## qmldir 与类型描述文件

从查询结果取得实际路径后再安装。先检查变量是否非空、文件是否在生成阶段存在；有些文件在构建阶段生成，不能在 configure 阶段用 `EXISTS` 做过早判断。可使用 `install(FILES ...)` 或合适的生成期安装规则，但必须验证生成文件在 install 阶段可用。

QML 文件可能以资源形式嵌入，也可能按模块目录部署。不要假设安装一个 qmldir 就足够，也不要在不理解 `RESOURCE_PREFIX`、`NO_RESOURCE_TARGET_PATH`、`OUTPUT_DIRECTORY` 等设置时重复复制资源。

## 模块安装路径

模块目录必须与 QML 引擎的 import path 对应。例如模块 URI `com.example.mylib` 常见的相对目录为 `com/example/mylib`，但真实目标路径应从 Qt 查询结果和构建产物确认。

建议将模块安装到项目约定的 QML 安装根目录下，并在消费应用中将该根目录加入 `QQmlEngine::addImportPath()` 或通过部署环境配置。不要把 `${CMAKE_INSTALL_LIBDIR}/qt6/qml` 当作所有操作系统、发行版和 Qt 安装的唯一正确路径。

## 验证

1. 检查安装树中是否有预期的 qmldir。
2. 检查 qmldir 中 plugin 声明是否与实际文件名匹配。
3. 检查 plugin 的依赖库是否可被操作系统找到。
4. 使用独立 QML 应用设置 import path 并执行 `import <URI> <VERSION>`。
5. 如果模块只通过 backing library 静态注册到同一进程，则按该使用模式测试，不要误判必须加载 plugin。
