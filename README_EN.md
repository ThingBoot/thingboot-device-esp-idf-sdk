<p align="right">
  <a href="./README.md">中文</a> | English
</p>

<h1 align="center">ThingBoot Device SDK · ESP-IDF</h1>
<p align="center">ThingBoot Device SDK for ESP-IDF</p>
<p align="center"><b>Enterprise-grade free SDK for developers — works out of the box, zero learning curve</b></p>

---

> **Licensing & Billing**
>
> - The SDK is **free** for developers, distributed as a precompiled library (`.a` + headers), with no per-developer or per-build limits.
> - Each developer account gets **100 free device connections per year** — enough to cover a dev team's annual prototyping volume. Devices simply register on the ThingBoot Console.
> - Managing and controlling devices via the Open Platform API is metered and billed (mainly used by end customers; developers typically don't need it).
> - Fees apply only when a product enters **mass production**: the factory pays the platform access fee, plus optional Open Platform API usage fees.
> - With this policy, we hope to encourage developers to build and retrofit hardware products on the ThingBoot standard.
> - Redistribution, reverse engineering, or decompilation of the SDK in any form, or using it to develop competing products/platforms, is prohibited without authorization.

---

## Features

- **Full-stack connectivity**: built-in WiFi, Ethernet and 4G Cat.1, with optional BLE master/slave networking
- **Direct platform connection**: out-of-the-box MQTT/HTTPS cloud connection with auto-reconnect and OTA
- **LAN services**: HTTP/TCP interfaces in LAN-only mode for offline local control
- **BLE Mesh master/slave networking**: discovery and binding, ACK/retry, segmentation and neighbor forwarding
- **Minimal hardware effort**: developers only write drivers for LEDs, relays, sensors; the platform-side thing model closes the loop
- **Unified cross-platform API**: highly consistent with the ThingBoot Arduino SDK, enabling low-cost migration of application code
- **Precompiled & closed-source**: distributed as `.a` static libraries + headers; source code is not open

## Capability Overview

### Connectivity & Provisioning

- **WiFi**: multi-candidate connection (5 candidates + hidden APs), automatic reconnect, zombie-AP (connected but no Internet) detection and failover
- **AP provisioning**: automatic `TBC-<deviceID>` hotspot + HTTP config API when unconfigured — connect a phone and go
- **Engineering APs**: built-in safe / debug / config recognition plus developer-defined production-test APs with exact SSID matching

### Network Modes

- **WiFi**: built into the base library, works out of the box
- **Ethernet / GSM / BLE**: on-demand addons (W5500 SPI Ethernet, ML307 4G Cat.1)
- **BLE Mesh**: master/slave and gateway roles, discovery & binding (find/bind), neighbor forwarding, no WiFi channel alignment

### Platform Connection

- **Registration & activation**: reg/v4 signing protocol, activation-code verification, workbench assignment
- **MQTT**: 4 required topic subscriptions plus on-demand API subscription, last will, QoS1, automatic reconnect, per-topic windowed rate limits
- **Thing model**: full Order / Event / State / Config pipelines
- **Cloud API relay**: `device.Api` provides single-request asynchronous responses with cloud-side HTTP execution, avoiding device concurrency and TLS overhead
- **OTA**: three-stage flow (signed download → magic pre-check & flash → reboot → report at registration) with automatic retries
- **NTP**: dual-channel sync (via registration + MQTT), timezone management
- **Message limits**: payload up to 1024B (complete JSON), topic up to 128B, 1157B MQTT buffer; `publishMessage` returns an error enum, `reportEvent/reportState/replyMessage` remain `bool`, and failures are reported through `onDebug`

### Local & Private Deployment

- **LAN services**: HTTP/TCP interfaces in LAN-only mode — **local control even without Internet**
- **Private deployment**: private broker (MQTT credentials / topics / registration path override), private gateway (HTTP sync responses / heartbeat)
- **Three protocols on one port**: `gateway_info.proto=http|ws|tcp` selects the protocol at startup (default `http`; restart to change). HTTP provides serialized short connections for multiple clients; WS/TCP provide one real-time long connection with unified `action/mid/data` messages and event push. The root status page is HTTP-only, and long-connection direct control is mutually exclusive with hard-gateway HTTP downlink
- **LAN gateway management**: the presence of `gateway_info.ip` selects built-in direct control or external-gateway mode. UDP 19820 discovers candidates and device IDs own dynamic address mappings. Shared gateway passwords are removed in favor of per-device bidirectional signatures; custom API uplinks use an independent queue

### Gateway (addon)

- **Child table**: child ID / product type ID / active-time maintenance with persistence and automatic online detection (configurable timeout)
- **Message forwarding**: platform orders routed to children through the product's own transport (RF / RS485 / Zigbee, ...); child messages uplinked via the gateway
- **Platform consistency**: change events (add/remove/online/offline), reconciliation after child-ID set changes, platform management primitives — all built in, zero code

### Developer Experience

- **Addon model**: base library always linked + addons on demand (ether / gsm / ble / bridge / gateway) — `install()` and go
- **Debug logs**: always compiled in; register `device.onDebug()` to receive category-tagged logs, no build flags
- **Peripheral framework**: button debounce / long-press system menu (5 s provisioning, 7 s safe mode), three-state LED machine
- **Config system**: declarative config items (defaults / range checks / readable & writable via provisioning and platform)
- **Tooling**: JSON compatibility layer (Arduino_JSON usage), timers, full error-code set, boot logs that decode cleanly

## Supported Platforms

| Platform | Status |
|------|------|
| ESP32 | ✅ Supported |
| ESP32-S3 | ✅ Supported |
| ESP32-C6 | ✅ Supported |
| ESP32-C3 | ✅ Supported |
| ESP32-C2 (ESP8684, 4MB flash) | ✅ Supported (build verified) |
| ESP32-S2, etc. | Planned |

Precompiled libraries come in two layers, selected automatically via `IDF_TARGET`:

- **Base library** (always linked): `libthingboot_device_<chip>.a` — includes WiFi connectivity and all platform capabilities
- **Addon libraries** (linked on demand): `libthingboot_addon_net_<module>_<chip>.a` (`ether` / `gsm` / `ble`), `libthingboot_addon_bridge_<chip>.a`, and `libthingboot_addon_gateway_<chip>.a`

### Connectivity Addons

Ethernet / GSM / BLE are enabled on demand in two steps:

1. Enable `CONFIG_TBD_ETHER` / `CONFIG_TBD_GSM` / `CONFIG_TBD_BLE` in the project's `sdkconfig` (the component CMake links the matching addon library automatically);
2. Call the matching install function to register the driver before `device.setup()` (member-style calls are equivalent wrappers of the free functions `tb_addon_net_*_install()`):

```cpp
TbEthernetConfig ethernet;
ethernet.driver = TB_ETHERNET_DRIVER_W5500;
ethernet.spi.sck = 18;
ethernet.spi.miso = 19;
ethernet.spi.mosi = 23;
ethernet.spi.cs = 5;       // required
ethernet.spi.rst = 21;     // -1 when no hard-reset pin is used
ethernet.spi.irq = -1;     // poll_period_ms must be 0 when IRQ is enabled
ethernet.spi.host = TB_ETHERNET_SPI_HOST_SPI2;
ethernet.spi.frequency_hz = 8000000;
ethernet.spi.poll_period_ms = 1000;
device.Network.installEthernet(ethernet);

TbGsmConfig gsm;
gsm.driver = TB_GSM_DRIVER_ML307;
gsm.uart.uart_num = 1;
gsm.uart.tx_pin = 17;
gsm.uart.rx_pin = 16;
gsm.uart.baud = 115200;    // zero/auto baud is not supported by IDF
gsm.apn = "cmnet";
gsm.enable_pin = -1;
gsm.enable_active_low = true;
device.Network.installGSM(gsm);

device.Network.installBLE(); // BLE Mesh master/slave networking
```

SCK/MISO/MOSI default to 18/19/23 when set to `-1`, and the resolved pins must be valid on the selected target; SPI3 is available only on ESP32/ESP32-S3. Install only validates and copies configuration (including an internal APN copy); SPI/GPIO/UART are initialized during `device.setup()`. A structure-size mismatch returns 20003, an unknown driver returns 20001, and invalid or unsupported target configuration returns 20007.

Calling the related `Network` APIs without an installed driver returns `ERR_NETWORK_DRIVER_MISSING` (20002).

Call `device.Network.ignoreEngineering(true)` before setup to ignore SDK-built-in engineering APs while preserving brand-specific and explicitly registered production-test APs. Register up to five production-test APs before `device.setup()`; matching uses the exact full SSID, and registering the same SSID again updates its password and function code:

```cpp
device.Network.addTestAP("FACTORY-A01", "12345678", "A01");
// After entering production-test mode: device.Network.getTestCode()
```

Mesh business code ships with the BLE addon and is excluded when the addon is absent. A normal unbound IP device passively scans for a standard iBeacon for 4 seconds before WiFi initialization, using UUID `04D4BCBB-B3FA-4B94-BAD0-D2166CF564F1`; the first match enters configuration mode for that boot without authentication, acknowledgement or storage writes. `child_scan` opens both admission and discovery, reporting config candidates asynchronously through `child_found`. Long-pressing the system button no longer clears gateway/master bindings; unbinding and rebinding use authenticated platform or configuration paths.

### Bridge Addon

UART/SPI byte bridging uses a dedicated addon: enable `CONFIG_TBD_BRIDGE` and call `tb_addon_bridge_install()` before `device.setup()`, then use `device.Bridge.setupUart()` or `setupSpi()`. Bridge APIs return `ERR_NETWORK_DRIVER_MISSING` without the addon, and the base library does not compile the Bridge implementation.

### Gateway Addon

For gateway products (child device table maintenance + platform message forwarding, transport-agnostic): enable `CONFIG_TBD_GATEWAY` and call `device.Gateway.install(maxChildren)` before `device.setup()` to explicitly set the maximum number of child devices for the product (a wrapper of `tb_addon_gateway_install(maxChildren)`; install declares the role and allocates the table for that capacity), then register the child order callback via `device.Gateway.onChildOrder()`. See the "Gateway" chapter of the official documentation.

## Quick Start

> **Requirements**: ESP-IDF **≥ 5.1** (verified on 5.5.1; newer targets such as ESP32-C6/C2 require ≥ 5.1).
> Versions below 5.1 are not supported (the SDK uses 5.x APIs of esp-mqtt / NimBLE / TWDT, etc.).

### Option 1: As an ESP-IDF Component (Recommended)

#### 1. Add the component

In your ESP-IDF project, add it as a git submodule:

```bash
cd your-project
git submodule add https://github.com/ThingBoot/thingboot-device-esp-idf-sdk.git components/thingboot-device-esp-idf-sdk
```

Or point `EXTRA_COMPONENT_DIRS` to this repository in your project's root `CMakeLists.txt`:

```cmake
set(EXTRA_COMPONENT_DIRS "/path/to/thingboot-device-esp-idf-sdk")
```

#### 2. Include the header

```cpp
#include "ThingBootSDK.h"
```

#### 3. Write the application

```cpp
ThingBootDevice device;

extern "C" void app_main(void)
{
    printf("ThingBoot SDK version: %s\n", device.getVersion().c_str());
}
```

### Runtime Modes and Restart

`setMode()` records the requested system mode. The application decides whether and when to restart; the SDK never restarts automatically:

- **Before `device.setup()`**: the requested mode is applied during this initialization; no restart is needed.
- **After `device.setup()` starts**: the request applies only on the next boot. It does not change `SYS.mode` or reconfigure AP, BLE, network, or private-deployment subsystems.
- If several requests are made before being applied, the last one wins.
- `getMode()` returns the currently active mode. After a post-setup request, it continues to return the previous mode until restart.

```cpp
// Before setup(): enter config during this initialization
device.setMode("config");
device.setup();
```

```cpp
// While running: the active mode remains unchanged; platform applies on the next boot
device.setMode("platform");

// After replies and data persistence, the application chooses when to restart
device.restart();
```

#### 4. Build

```bash
idf.py build
```

> **Note (task stack sizes)**: ESP-IDF defaults the main task / esp_timer task stacks
> to only 3584 bytes, which is too small for this SDK (C++ call chains + JSON/HTTP work)
> and will crash at startup (stack overflow). Add to your project's `sdkconfig.defaults`
> (already included in this repo's examples):
>
> ```ini
> CONFIG_ESP_MAIN_TASK_STACK_SIZE=8192
> CONFIG_ESP_TIMER_TASK_STACK_SIZE=8192
> ```

### Option 2: PlatformIO

In your project's `platformio.ini`:

```ini
[env:esp32]
platform = espressif32
board = esp32dev
framework = espidf
```

Place this repository under your project's `components/` directory (or configure `EXTRA_COMPONENT_DIRS` as in Option 1), then run `pio run`.

See the full example in [examples/GetVersion](examples/GetVersion).

## API Compatibility Notes

This SDK is highly consistent with the ThingBoot Arduino SDK. The only differences are platform-imposed:

| Item | Arduino | ESP-IDF |
|---|---|---|
| String type | `String` (Arduino) | `std::string` (C++ standard library) |
| Millisecond timing | `millis()` | `tb_millis()` |
| Serial port selection | `HardwareSerial` reference | `uart_num` port number |
| Connectivity extensions | Compile-time variant macros | Addon libraries + runtime install (see above) |

See the official documentation for the full list.

## Directory Structure

```plain
thingboot-device-esp-idf-sdk/
├── CMakeLists.txt              # ESP-IDF component registration (links prebuilt library)
├── idf_component.yml           # IDF component manager manifest
├── include/
│   ├── ThingBootSDK.h          # Public API header
│   └── ThingBootSDK/           # Public headers split by module
├── lib/
│   ├── libthingboot_device_<chip>.a          # Base precompiled library (always linked)
│   ├── libthingboot_addon_net_<module>_<chip>.a # Connectivity addons (ether/gsm/ble)
│   └── libthingboot_addon_bridge_<chip>.a     # UART/SPI Bridge addon (on demand)
├── examples/
│   └── GetVersion/             # Minimal example project
├── VERSION
├── README.md
├── README_EN.md
├── LICENSE.md
└── THIRD_PARTY_NOTICES.md
```

## Third-Party Open Source Notice

This SDK is built on the following open source projects, whose licenses are independent of the SDK's commercial terms:

| Project | Repository | License |
|---|---|---|
| ESP-IDF | https://github.com/espressif/esp-idf | Apache-2.0 |

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for details. You are responsible for ensuring your final firmware complies with the licenses of all open source components used.

## Licensing & Billing

- **Free SDK**: free to download, compile and develop with; no per-developer or per-build limits.
- **100 free devices per year**: each developer account can connect 100 devices per year at no charge (covers prototyping volume); register devices on the [ThingBoot Console](https://console.thingboot.com).
- **Production-stage billing**: once a product enters mass production, the factory pays the platform access fee; Open Platform API usage (optional, mainly for end customers) is metered separately.
- **Purchase & inquiries**: contact `license@thingboot.com` or purchase via the ThingBoot Console.

## Technical Support

- Technical support: `support@thingboot.com`
- Licensing: `license@thingboot.com`
- Documentation: [docs.thingboot.com](https://www.thingboot.com/document/fb9d5f99e09c8673/)

---

**Copyright © 2026 ThingBoot Technology Co., Ltd. All rights reserved.**
