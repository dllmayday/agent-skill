# 版本与依赖管理

## Qt 版本

本 Skill 的验证基准是 Qt 6.8.3。推荐配置：

```cmake
find_package(Qt6 6.8.3 REQUIRED COMPONENTS Core Qml Quick)
```

这表示最低版本为 6.8.3，不表示严格锁定 6.8.3。严格锁定时使用 `EXACT`，但会降低消费者环境兼容性。

## CMake 与 C++ 标准

- 最低 CMake：3.21（若使用的 Qt 6.8.3 安装包或项目命令要求更高版本，以实际要求为准）。
- C++：默认 C++17。
- 不要因机器上安装了更新 Qt 就在基准 Skill 中无意引入更新版本 API。

## PUBLIC / PRIVATE 依赖判断

- 公共头文件直接包含或公开暴露的 Qt 类型：对应 Qt 模块通常需要 `PUBLIC`。
- 仅实现文件使用的 Qt 模块：通常 `PRIVATE`。
- 公共 API 暴露的第三方类型：消费者需要该依赖，通常应传播为 `PUBLIC`，并在 Config 中 `find_dependency()`。
- 私有实现依赖：避免无必要地传播到消费者。

## Config 与依赖

`MyQmlLibConfig.cmake` 应先查找导出接口依赖，再 include Targets 文件。依赖列表必须根据真实 `INTERFACE_LINK_LIBRARIES` 和公共头文件确定。

不要因为库内部使用 Qt Quick，就自动把 Qt Quick 设为公共依赖；也不要因为 Config 文件模板方便而无条件 find 所有 Qt 组件。

## 版本兼容策略

明确区分：

- 项目/包版本：例如 `MyQmlLib 1.2.0`。
- QML 模块版本：例如 `URI com.example.mylib VERSION 1.0`。
- Qt 版本：例如 `Qt 6.8.3`。
- ABI 版本：由项目兼容策略决定。

这几种版本不能混为一谈。对外发布时应维护变更记录，并明确 ABI 是否兼容。
