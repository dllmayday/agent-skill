# QML 消费者验证

创建一个独立 Qt Quick/QML 应用，并在其 `QQmlEngine` 中加入安装后的 QML import 根目录：

```cpp
engine.addImportPath("/absolute/path/to/install/qml");
```

然后在 QML 文件中验证：

```qml
import QtQuick
import com.example.mylib 1.0

MyQmlType {
}
```

将 `/absolute/path/to/install/qml` 替换为实际安装根目录（该目录下应包含 `com/example/mylib`）。具体安装布局取决于 `qt_add_qml_module()` 的资源和输出配置，必须与安装产物核对。
