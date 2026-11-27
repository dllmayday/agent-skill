# 公共 C++ API 设计

## 公共头文件边界

- 所有承诺给外部消费者使用的头文件放入 `include/<PackageName>/`。
- 头文件必须自包含：单独 include 时不依赖消费者偶然提前 include 其他头文件。
- 公共头文件不得包含工程内部相对路径。
- 不要把 QML 生成目录、私有源码目录暴露为 PUBLIC include directory。
- 公共类和导出宏应使用稳定、唯一的命名空间或前缀。

## QObject 类

```cpp
class MYQMLLIB_EXPORT MyService : public QObject
{
    Q_OBJECT
public:
    explicit MyService(QObject *parent = nullptr);
};
```

如果头文件包含 `Q_OBJECT`，必须确保该头文件被 CMake AUTOMOC 扫描。可将其列入 `qt_add_qml_module(... SOURCES ...)` 或目标源文件列表。

## 同时供 C++ 与 QML 使用

同一类同时作为公共 C++ API 和 QML 注册类型时：

- 头文件放入公共 include 目录。
- 使用正确的导出宏。
- 按需添加 `QML_ELEMENT` / `QML_NAMED_ELEMENT`。
- 将头文件和实现文件加入 QML module 的 `SOURCES`。
- 确保注册宏、URI、模块版本与目标配置一致。
- 通过 C++ 消费测试和 QML import 测试分别验证。

## PIMPL 与 ABI

如果库需要跨版本二进制兼容，考虑 PIMPL：

```cpp
class MYQMLLIB_EXPORT MyService
{
public:
    MyService();
    ~MyService();

    MyService(MyService &&) noexcept;
    MyService &operator=(MyService &&) noexcept;

    QString process(const QString &input) const;

private:
    class Impl;
    std::unique_ptr<Impl> d;
};
```

此示例需要在头文件中包含 `<memory>`，并在实现文件中定义析构函数及 Impl。QObject 派生类的生命周期、父子对象所有权和拷贝语义需单独设计，不要机械套用此示例。

## 线程与所有权

- 明确 QObject 的线程归属和 parent 所有权。
- 不要从非所属线程直接操作 QObject。
- 公共 API 文档应说明对象生命周期、异步回调和信号槽行为。
- 避免将内部实现类型暴露为公共 ABI。
