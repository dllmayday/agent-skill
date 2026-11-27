# 独立消费者测试模板

本目录用于验证安装后的包，不应通过源码目录 include 私有头文件。

1. 先构建并安装库到独立前缀。
2. 在 `cpp-consumer` 中通过 `find_package(MyQmlLib CONFIG REQUIRED)` 链接安装目标。
3. 在 `qml-consumer` 中设置 QML import 根目录并执行 `import com.example.mylib 1.0`。
4. 按实际工程补齐 `main.cpp`、QML 类型和部署路径。

此压缩包提供测试目录约定与验收流程；由于具体公共类实现、QML 类型和平台套件由项目决定，不能提供一个无需替换占位符即可通过运行测试的完整二进制示例。
