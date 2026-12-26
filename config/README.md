# ThingBoot SDK 配置模板

这些文件是供 ThingBoot Studio 合并到项目中的模板，不会被 IDF 组件自动加载。

## 模板选择

- `common.conf`：通用任务栈与自定义分区表配置。
- `mcu/esp32c2.conf`：仅用于 26 MHz 晶振、4 MB Flash 的 ESP8684H/ESP32-C2。
- `scenes/ble.conf`：启用 NimBLE，放在 BLE 场景配置之前。
- `scenes/ble_mesh_c2.conf`：C2 直连（单跳）低内存 Mesh 配置，启用大容量扩展广播并固定 NimBLE 上下文；Mesh 工作队列栈仅在 Mesh 启动时分配。
- `scenes/ble_mesh_c2_multihop.conf`：多跳仍使用 ADV；与直连一样只保留一个配网 GATT 连接和一个 GATT 过程。

`templates.json` 的 `includes` 已给出依赖关系。应用顺序为通用配置 → MCU → BLE 场景 → 多跳增量。`match` 用于匹配 MCU、硬件约束、addon 和场景，插件不应把 C2 参数应用到其他芯片或硬件规格不符的 C2 模组。

## 应用规则

- 产品显式配置优先；不得静默覆盖产品已有值。与最低运行要求冲突时，应展示差异并提示用户确认。
- 建议由插件维护受管配置区及模板 ID/版本，模板更新只更新受管区域。
- 修改 `sdkconfig.defaults` 不会覆盖已有 `sdkconfig` 或 `sdkconfig.<env>`。插件需要处理有效配置与缓存，提供差异预览和备份，不能只复制模板后直接烧录。
- 分区表 Kconfig 与 PlatformIO 的 `board_build.partitions` 必须同时保持一致。
- 模板不包含产品密钥，也不改变 `Gateway.install(maxChildren)` 的产品容量要求。
- 多跳模板不再增加 GATT 连接或过程数；Mesh 中继全部走 ADV，SDK 内部的邻居/发现表当前固定为 2。

这些模板描述的是构建配置，不代替 `tb_addon_net_ble_install()` 或其他 addon 安装调用。
