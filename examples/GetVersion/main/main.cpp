#include <stdio.h>
#include "ThingBootSDK.h"

ThingBootDevice device;

extern "C" void app_main(void)
{
    printf("ThingBoot SDK version: %s\n", device.getVersion().c_str());

    // 链接完整性哨兵：引用 Gateway/公开符号，防止模块实现漏进 base 库
    // （未 install gateway addon 时返回 0，无运行时副作用）
    (void)device.Gateway.countChildren();
    (void)device.Message.mid();

#if CONFIG_TBD_ETHER
    TbEthernetConfig ethernet_config;
    ethernet_config.spi.cs = 5;
    (void)device.Network.installEthernet(ethernet_config);
#endif

#if CONFIG_TBD_GSM
    TbGsmConfig gsm_config;
    gsm_config.uart.uart_num = 1;
    gsm_config.uart.tx_pin = 17;
    gsm_config.uart.rx_pin = 16;
    (void)device.Network.installGSM(gsm_config);
#endif
}
