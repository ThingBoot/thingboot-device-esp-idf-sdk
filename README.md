<p align="right">
  <a href="./README_EN.md">English</a> | 中文
</p>

<h1 align="center">芯步设备 SDK · ESP-IDF 版</h1>
<p align="center">ThingBoot Device SDK for ESP-IDF</p>
<p align="center"><b>面向开发者的企业级免费 SDK —— 开箱即用，零学习成本</b></p>

---

> **授权与计费说明**
>
> - 本 SDK **免费**向开发者开放，以预编译库（`.a` + 头文件）形式分发，不限开发人数、不限编译次数。
> - 每个开发者帐号每年享有 **100 台设备免费接入额度**——几乎覆盖一个开发者团队全年产品开发涉及的样机量；设备在芯步控制台注册即可接入。
> - 通过开放平台调用 API 管理和控制设备按量收费（该部分主要面向终端客户，开发者通常无需使用）。
> - 仅在产品进入**量产阶段**时，才向工厂收取平台接入费，以及开放平台接口调用费（可选）。
> - 我们希望通过这个措施，鼓励开发者使用芯步标准来开发和改造硬件产品。
> - 未经授权，禁止以任何形式再分发、逆向工程、反编译本 SDK，或基于本 SDK 开发同类产品/平台。

---

## 特性

- **全栈网络接入**：内置 WiFi、以太网、4G Cat.1，并支持按需启用 BLE 主从组网
- **平台直连**：开箱即用的 MQTT/HTTPS 平台连接，支持自动重连与 OTA 升级
- **局域网服务**：纯局域网模式下开放 HTTP/TCP 接口，支持无网本地控制
- **BLE Mesh 主从组网**：发现绑定、ACK/重传、分包与邻接消息转发
- **硬件极简**：开发者仅需编写 LED、继电器、传感器等硬件驱动，平台端定义物模型即可完成功能闭环
- **跨平台接口统一**：与芯步 Arduino 版 SDK 接口高度一致，应用代码可低成本跨平台迁移
- **预编译闭源**：以 `.a` 静态库 + 头文件分发，源码不开放

## 功能概览

### 接入与配网

- **WiFi 联网**：多候选连接（5 个候选 + 隐藏热点）、断线自动重连、僵尸热点（能连但无外网）识别与换网
- **AP 配网**：未配置时自动开放 `TBC-<设备ID>` 热点 + HTTP 配置接口，手机直连即配
- **工程 AP**：safe / debug / config 内置识别，开发者可注册自定义产测 AP——产线测试与开发调试零模板接入

### 网络形态

- **WiFi**：base 库内置，开箱即用
- **以太网 / GSM / BLE**：addon 按需启用（W5500 SPI 以太网、ML307 4G Cat.1）
- **BLE Mesh 主从组网**：支持主从 / 网关、发现绑定（find/bind）、邻接消息转发，无需 WiFi 信道对齐

### 平台连接

- **注册与激活**：reg/v4 签名协议、激活码校验、工作台归属
- **MQTT**：4 个必需主题订阅 + API 按需订阅、遗嘱消息、QoS1、断线自动重连、全主题窗口限频
- **物模型**：命令（Order）/ 事件（Event）/ 状态（State）/ 配置（Config）全链路
- **API 云代发**：`device.Api` 单请求异步应答，平台代发 HTTP，避免设备并发与 TLS 开销
- **OTA 升级**：三段式流程（签名下载 → 魔数预检烧写 → 重启 → 注册时上报结果），失败自动重试
- **NTP 对时**：注册顺带 + MQTT 请求双通路，时区管理
- **消息边界**：Payload 最大 1024B（含完整 JSON）、Topic 最大 128B，MQTT 缓冲区 1157B；`publishMessage` 返回错误枚举，`reportEvent/reportState/replyMessage` 保持 `bool`，失败原因通过 `onDebug` 输出

### 本地与私有化

- **局域网服务**：纯局域网模式开放 HTTP/TCP 接口，**无网也可本地控制**
- **私有化部署**：私有 broker（MQTT 参数 / 主题 / 注册路径替换）、私有网关（HTTP 同步应答 / 心跳）
- **单端口三协议**：`gateway_info.proto=http|ws|tcp` 启动时选定（默认 `http`，修改后重启生效）；HTTP 多客户端串行短连接，WS/TCP 单长连接实时控制，统一 `action/mid/data` 与事件下推；根目录状态页仅 HTTP，长连接直控与硬网关 HTTP 下行互斥
- **LAN 网关管理**：`gateway_info.ip` 字段存在性区分内置直连与外置网关；UDP 19820 发现候选，按设备 ID 维护动态地址；取消共享网关密码，双向使用每设备密码签名，自定义 API 上行走独立队列

### 网关（addon）

- **子设备表**：ID / 产品类型 ID / 活动时间维护，持久化存储，在线状态自动判定（可配时限）
- **消息转发**：平台命令按子设备查表转发到产品传输层（RF / RS485 / Zigbee 等自定），子设备消息经网关上行
- **平台一致性**：变更即上报（增删 / 上下线事件）、子设备 ID 集合变化后对账、平台增删查管理原语，SDK 内置零实现

### 开发体验

- **addon 模型**：base 库必链 + addon 按需追加（ether / gsm / ble / bridge / gateway），`install()` 即启用
- **调试日志**：全库恒带，`device.onDebug()` 注册即输出，按模块分类过滤，无需编译开关
- **外设框架**：按钮消抖 / 长按系统菜单（5s 配网 / 7s 安全模式）、LED 三态状态机
- **配置体系**：Config 声明式配置项（默认值 / 范围校验 / 配网与平台可读写）
- **工具链**：JSON 兼容层（Arduino_JSON 用法）、Timer 定时器、全量错误码、异常解码友好的启动日志

## 支持平台

| 平台 | 状态 |
|------|------|
| ESP32 | ✅ 支持 |
| ESP32-S3 | ✅ 支持 |
| ESP32-C6 | ✅ 支持 |
| ESP32-C3 | ✅ 支持 |
| ESP32-C2（ESP8684，4MB Flash） | ✅ 已支持（编译验证通过） |
| ESP32-S2 等 | 计划支持 |

预编译库分两层，按 `IDF_TARGET` 自动选择：

- **base 库**（必链）：`libthingboot_device_<芯片>.a`，内含 WiFi 联网与全部平台能力
- **addon 库**（按需追加）：联网模块为 `libthingboot_addon_net_<模块>_<芯片>.a`（`ether` / `gsm` / `ble`）；Bridge 为 `libthingboot_addon_bridge_<芯片>.a`，网关为 `libthingboot_addon_gateway_<芯片>.a`

### 联网扩展（addon）

以太网 / GSM / BLE 以 addon 形式按需启用，两步：

1. 在工程 `sdkconfig` 中打开 `CONFIG_TBD_ETHER` / `CONFIG_TBD_GSM` / `CONFIG_TBD_BLE`（组件 CMake 自动追加链接对应 addon 库）；
2. 在 `device.setup()` 之前调用对应安装函数注册驱动（成员写法为自由函数 `tb_addon_net_*_install()` 的转发版，等价）：

```cpp
TbEthernetConfig ethernet;
ethernet.driver = TB_ETHERNET_DRIVER_W5500;
ethernet.spi.sck = 18;
ethernet.spi.miso = 19;
ethernet.spi.mosi = 23;
ethernet.spi.cs = 5;       // 必填
ethernet.spi.rst = 21;     // -1 表示无硬复位引脚
ethernet.spi.irq = -1;     // 使用 IRQ 时，poll_period_ms 必须为 0
ethernet.spi.host = TB_ETHERNET_SPI_HOST_SPI2;
ethernet.spi.frequency_hz = 8000000;
ethernet.spi.poll_period_ms = 1000;
device.Network.installEthernet(ethernet);

TbGsmConfig gsm;
gsm.driver = TB_GSM_DRIVER_ML307;
gsm.uart.uart_num = 1;
gsm.uart.tx_pin = 17;
gsm.uart.rx_pin = 16;
gsm.uart.baud = 115200;    // IDF 不支持 0/自动协商
gsm.apn = "cmnet";
gsm.enable_pin = -1;
gsm.enable_active_low = true;
device.Network.installGSM(gsm);

device.Network.installBLE(); // BLE Mesh 主从组网
```

SCK/MISO/MOSI 为 `-1` 时分别使用 18/19/23，解析后的最终引脚必须受当前目标支持；SPI3 仅在 ESP32/ESP32-S3 上可用。install 只校验并复制配置（APN 复制到内部存储），SPI/GPIO/UART 在 `device.setup()` 中初始化。结构大小不匹配返回 20003，未知驱动返回 20001，无效或当前目标不支持的配置返回 20007。

未安装驱动时调用相关 `Network` 接口返回 `ERR_NETWORK_DRIVER_MISSING`（20002）。

`device.Network.ignoreEngineering(true)` 可在 setup 前忽略 SDK 内置工程 AP，品牌 AP 与显式注册的产测 AP 仍正常识别。产测 AP 在 `device.setup()` 前注册，最多 5 个，按完整 SSID 精确匹配；重复 SSID 会更新密码和功能码：

```cpp
device.Network.addTestAP("FACTORY-A01", "12345678", "A01");
// 进入产测模式后可读取功能码：device.Network.getTestCode()
```

BLE 业务实现随 BLE addon 提供，未安装时不编译 Mesh 业务。普通未绑定 IP 设备在 WiFi 初始化前被动扫描 4 秒标准 iBeacon 入口广播，UUID 为 `04D4BCBB-B3FA-4B94-BAD0-D2166CF564F1`；首次识别即进入本次配置模式，不鉴权、不应答、不写存储。`child_scan` 同时开放入网与发现，配置候选异步通过 `child_found` 上报。系统按钮不再通过长按清除 gateway/master 绑定，解绑与换绑走平台鉴权或配置通道。

### Bridge（addon）

UART/SPI 字节桥接由独立 addon 提供：开启 `CONFIG_TBD_BRIDGE`，在 `device.setup()` 前调用 `tb_addon_bridge_install()`，再使用 `device.Bridge.setupUart()` 或 `setupSpi()`。未安装时调用 Bridge 接口返回 `ERR_NETWORK_DRIVER_MISSING`，base 不编译 Bridge 实现。

### 网关（addon）

网关类产品（子设备表维护 + 平台消息转发，与传输层无关）：开启 `CONFIG_TBD_GATEWAY`，并在 `device.setup()` 前调用 `device.Gateway.install(maxChildren)` 显式指定产品允许的最大子设备数（自由函数 `tb_addon_gateway_install(maxChildren)` 的转发版；install 即角色，表空间按该容量分配），再用 `device.Gateway.onChildOrder()` 注册子设备命令回调。详见官方文档「网关」章节。

## 快速开始

> **环境要求**：ESP-IDF **≥ 5.1**（已在 5.5.1 验证；ESP32-C6/C2 等新型号需 ≥ 5.1）。
> 低于 5.1 的版本不受支持（SDK 使用了 5.x 的 esp-mqtt / NimBLE / TWDT 等接口）。

### 方式一：作为 ESP-IDF 组件引入（推荐）

#### 1. 添加组件

在你的 ESP-IDF 工程中，以 git submodule 方式引入：

```bash
cd your-project
git submodule add https://github.com/ThingBoot/thingboot-device-esp-idf-sdk.git components/thingboot-device-esp-idf-sdk
```

或者在工程根目录的 `CMakeLists.txt` 中通过 `EXTRA_COMPONENT_DIRS` 指向本仓库：

```cmake
set(EXTRA_COMPONENT_DIRS "/path/to/thingboot-device-esp-idf-sdk")
```

#### 2. 包含头文件

```cpp
#include "ThingBootSDK.h"
```

#### 3. 编写应用

```cpp
ThingBootDevice device;

extern "C" void app_main(void)
{
    printf("ThingBoot SDK version: %s\n", device.getVersion().c_str());
}
```

### 运行模式与重启

`setMode()` 设置期望运行模式，是否重启由应用决定，SDK 不自动重启：

- 在 `device.setup()` **之前**调用：指定本次系统初始化使用的模式，无需重启。
- 在 `device.setup()` **开始之后**调用：只登记下次启动的一次性请求，不改变当前生效模式，也不切换 AP、BLE、网络或私有化子系统。
- 多次设置但尚未应用时，最后一次请求生效。
- `getMode()` 返回当前实际生效模式；运行期设置后、重启前仍返回旧模式。

```cpp
// setup() 前：本次初始化进入 config
device.setMode("config");
device.setup();
```

```cpp
// 系统运行中：当前模式不变，仅下次启动进入 platform
device.setMode("platform");

// 完成应答和数据保存后，由应用自行选择重启时机
device.restart();
```

#### 4. 编译

```bash
idf.py build
```

> **注意（任务栈大小）**：ESP-IDF 默认主任务/esp_timer 任务栈仅 3584 字节，
> 不足以运行本 SDK（C++ 调用链 + JSON/HTTP 操作），会导致启动崩溃（栈溢出）。
> 请在工程的 `sdkconfig.defaults` 中加入（本仓库示例工程已内置）：
>
> ```ini
> CONFIG_ESP_MAIN_TASK_STACK_SIZE=8192
> CONFIG_ESP_TIMER_TASK_STACK_SIZE=8192
> ```

### 方式二：PlatformIO

在项目的 `platformio.ini` 中：

```ini
[env:esp32]
platform = espressif32
board = esp32dev
framework = espidf
```

将本仓库放入工程的 `components/` 目录（或按方式一配置 `EXTRA_COMPONENT_DIRS`），然后执行 `pio run`。

完整示例见 [examples/GetVersion](examples/GetVersion)。

## 接口兼容性说明

本 SDK 与芯步 Arduino 版 SDK 接口高度一致，仅存在以下平台差异：

| 差异点 | Arduino 版 | ESP-IDF 版 |
|---|---|---|
| 字符串类型 | `String`（Arduino） | `std::string`（C++ 标准库） |
| 毫秒计时 | `millis()` | `tb_millis()` |
| 串口指定 | `HardwareSerial` 引用 | `uart_num` 端口号 |
| 联网扩展 | 编译期变体宏 | addon 库 + 运行期安装（见上文） |

完整差异说明见官方文档。

## 目录结构

```plain
thingboot-device-esp-idf-sdk/
├── CMakeLists.txt              # ESP-IDF 组件注册（链接预编译库）
├── idf_component.yml           # IDF 组件管理器清单
├── include/
│   ├── ThingBootSDK.h          # 公共 API 头文件
│   └── ThingBootSDK/           # 按模块拆分的公共头文件
├── lib/
│   ├── libthingboot_device_<芯片>.a          # base 预编译闭源库（必链）
│   ├── libthingboot_addon_net_<模块>_<芯片>.a # 联网 addon（ether/gsm/ble 按需）
│   └── libthingboot_addon_bridge_<芯片>.a     # UART/SPI Bridge addon（按需）
├── examples/
│   └── GetVersion/             # 最小示例工程
├── VERSION
├── README.md
├── README_EN.md
├── LICENSE.md
└── THIRD_PARTY_NOTICES.md
```

## 第三方开源软件声明

本 SDK 基于以下开源项目构建，其授权协议独立于本 SDK 的商业条款：

| 项目 | 仓库 | 许可证 |
|---|---|---|
| ESP-IDF | https://github.com/espressif/esp-idf | Apache-2.0 |

详见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。用户需确保最终固件符合所使用开源组件的许可证要求。

## 授权与计费

- **SDK 免费开放**：开发者可免费下载、编译、开发，不限开发人数和编译次数。
- **每年 100 台免费接入**：每个开发者帐号每年可免费接入 100 台设备（覆盖开发样机量），设备在 [芯步控制台](https://console.thingboot.com) 注册即可接入。
- **量产阶段计费**：产品进入量产阶段后，由工厂支付平台接入费；开放平台 API 调用（可选，主要面向终端客户）按量计费。
- **购买与咨询**：联系 `license@thingboot.com` 或通过芯步控制台。

## 技术支持

- 技术支持：`support@thingboot.com`
- 销售授权：`license@thingboot.com`
- 官方文档：[docs.thingboot.com](https://www.thingboot.com/document/fb9d5f99e09c8673/)

---

**版权所有 © 2026 芯步（ThingBoot）科技有限公司。保留所有权利。**
