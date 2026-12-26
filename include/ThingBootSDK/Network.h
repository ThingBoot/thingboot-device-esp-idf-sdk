#ifndef THINGBOOT_SDK_NETWORK_H
#define THINGBOOT_SDK_NETWORK_H

class ThingBootDevice;

enum TbEthernetDriverType : uint8_t {
    TB_ETHERNET_DRIVER_W5500 = 0
};

enum TbEthernetSpiHost : uint8_t {
    TB_ETHERNET_SPI_HOST_DEFAULT = 0,
    TB_ETHERNET_SPI_HOST_SPI2,
    TB_ETHERNET_SPI_HOST_SPI3
};

struct TbEthernetSpiConfig {
    int8_t sck;
    int8_t miso;
    int8_t mosi;
    int8_t cs;
    int8_t rst;
    int8_t irq;
    TbEthernetSpiHost host;
    uint32_t frequency_hz;
    uint32_t poll_period_ms;
};

struct TbEthernetConfig {
    uint16_t struct_size;
    TbEthernetDriverType driver;
    union {
        TbEthernetSpiConfig spi;
    };

    TbEthernetConfig() : struct_size(sizeof(TbEthernetConfig)), driver(TB_ETHERNET_DRIVER_W5500)
    {
        spi.sck = -1;
        spi.miso = -1;
        spi.mosi = -1;
        spi.cs = -1;
        spi.rst = -1;
        spi.irq = -1;
        spi.host = TB_ETHERNET_SPI_HOST_DEFAULT;
        spi.frequency_hz = 8000000;
        spi.poll_period_ms = 1000;
    }
};

enum TbGsmDriverType : uint8_t {
    TB_GSM_DRIVER_ML307 = 0
};

struct TbGsmUartConfig {
    uint8_t uart_num;
    int8_t tx_pin;
    int8_t rx_pin;
    uint32_t baud;
};

struct TbGsmConfig {
    uint16_t struct_size;
    TbGsmDriverType driver;
    TbGsmUartConfig uart;
    const char* apn;
    int8_t enable_pin;
    bool enable_active_low;

    TbGsmConfig() : struct_size(sizeof(TbGsmConfig)), driver(TB_GSM_DRIVER_ML307),
        apn("cmnet"), enable_pin(-1), enable_active_low(true)
    {
        uart.uart_num = 1;
        uart.tx_pin = -1;
        uart.rx_pin = -1;
        uart.baud = 115200;
    }
};

// 联网 addon 在 device.setup() 前安装；install 只校验并复制配置，不操作硬件。
uint16_t tb_addon_net_ether_install(const TbEthernetConfig& config);
uint16_t tb_addon_net_gsm_install(const TbGsmConfig& config);
uint16_t tb_addon_net_ble_install();

class ThingBootNetwork {
private:
    ThingBootDevice* _device;

public:
    ThingBootNetwork(ThingBootDevice* device = nullptr) : _device(device) {}

    uint16_t installEthernet(const TbEthernetConfig& config) { return tb_addon_net_ether_install(config); }
    uint16_t installGSM(const TbGsmConfig& config) { return tb_addon_net_gsm_install(config); }
    uint16_t installBLE() { return tb_addon_net_ble_install(); }

    JSONVar getNetworkInfo();

    // 首次联网延迟（秒，0=不延迟，最大 3600）；每次启动最多等待一次。
    void setNetworkDelay(uint32_t seconds);

    // 忽略 SDK 内置工程热点；品牌信息中的工程热点仍按原规则识别。
    void ignoreEngineering(bool ignore = true);

    // 在 device.setup() 前注册产测 AP，最多 5 个；重复 SSID 更新密码和功能码。
    bool addTestAP(const char* ssid, const char* psk, const char* code);

    // 当前产测功能码；未进入产测模式时返回空字符串。
    std::string getTestCode();

    void connectWiFi();
    bool connectWiFi(const char* ssid, const char* psk);
    void disconnectWiFi();
    void clearWiFiConfig();
    bool addWiFiConfig(const char* ssid, const char* psk);
    bool addWiFiConfig(const char* ssid, const char* psk, uint8_t pos);
    bool updateWiFiConfig(const char* ssid, const char* psk);
    bool deleteWiFiConfig(const char* ssid);
    bool deleteWiFiConfig(uint8_t pos);
    JSONVar getWiFiConfig();

    std::string tryConnectEthernet();
    bool connectEthernet();
    void disconnectEthernet();

    std::string tryConnectGSM();
    bool connectGSM();
    void disconnectGSM();

    // 在 device.loop() 主循环上下文触发；OFFLINE 时 type 为断开前的网络类型。
    void onNetworkChange(std::function<void(NETWORK_EVENT event, const char* type)> callback);
};

#endif
