# 调用方使用方式

## 场景 A：同工程 add_subdirectory / FetchContent

```cmake
add_subdirectory(path/to/MyQmlLib)

add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE MyQmlLib)
```

```cpp
#include <MyQmlLib/MyService.h>

int main()
{
    MyService service;
    const auto result = service.process(QStringLiteral("hello"));
    Q_UNUSED(result);
}
```

此方式适合同一构建树中的开发和集成测试。它不能代替安装包测试。

## 场景 B：安装后 find_package

```cmake
find_package(MyQmlLib 1.0 CONFIG REQUIRED)

add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE MyQmlLib::MyQmlLib)
```

消费方只包含公共头文件：

```cpp
#include <MyQmlLib/MyService.h>
```

不要包含 `com/example/mylib/` 下的内部 QML 注册头文件。

## 场景 C：QML import

```qml
import QtQuick
import com.example.mylib 1.0

MyQmlType {
}
```

消费应用必须让 QML 引擎能够找到模块目录，并且在动态 plugin 模式下能够加载 plugin 及其依赖。可通过 `QQmlEngine::addImportPath()` 设置 import 根目录。

## 独立消费测试要求

- 在单独目录创建消费者工程。
- 配置时通过 `CMAKE_PREFIX_PATH` 指向安装前缀。
- 不允许引用原始库源码目录。
- 检查公共头文件是否完整安装。
- 检查 Qt 与第三方 imported targets 是否由 Config 正确解析。
- 分别测试 C++ 链接和 QML import。
