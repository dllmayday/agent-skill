# 导出宏与符号可见性

## 独立导出宏

每个共享库使用独立导出宏。宏名称必须在 CMake 和 C++ 中完全一致，建议全大写。

```cpp
#pragma once
#include <QtCore/QtGlobal>

#if defined(MYQMLLIB_LIBRARY)
#  define MYQMLLIB_EXPORT Q_DECL_EXPORT
#else
#  define MYQMLLIB_EXPORT Q_DECL_IMPORT
#endif
```

CMake：

```cmake
target_compile_definitions(MyQmlLib PRIVATE MYQMLLIB_LIBRARY)
```

不要出现 `MyQmlLib_LIBRARY` 与 `MYQMLLIB_LIBRARY` 大小写不一致的情况。

## 公共类示例

```cpp
#pragma once

#include <MyQmlLib/MyQmlLibGlobal.h>
#include <QObject>
#include <QString>

class MYQMLLIB_EXPORT MyService : public QObject
{
    Q_OBJECT
public:
    explicit MyService(QObject *parent = nullptr);
    QString process(const QString &input) const;
};
```

若该类同时注册到 QML，可按模块注册要求添加 `QML_ELEMENT` 或 `QML_NAMED_ELEMENT(...)`，并将对应头文件和实现文件列入 `qt_add_qml_module(... SOURCES ...)`。不要同时采用自动注册和手动 `qmlRegisterType()`，除非明确有特殊注册需求。

## Windows 注意事项

- DLL 本体属于 `RUNTIME` 安装产物。
- DLL 导入库 `.lib` 属于 `ARCHIVE` 安装产物。
- 导出类中的 QObject 元对象、虚函数和非内联成员实现应由正确的 DLL 导出。
- 公共 API 的编译器、运行库、架构和 Qt 版本应与消费者兼容。

## 符号可见性

如果项目启用了隐藏默认符号可见性（例如 `CXX_VISIBILITY_PRESET hidden`），必须确保公共 API 符号通过导出宏显式导出。不要在没有验证的情况下对 Qt 元对象代码和 plugin target 套用全局可见性设置。

## API 与 ABI

导出宏只解决符号可见性，不保证 ABI 稳定。公共类布局、基类、虚函数、成员变量、编译器 ABI、Qt 版本和运行库都会影响二进制兼容。长期分发的库优先考虑 PIMPL、稳定接口和明确的版本策略。
