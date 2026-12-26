#ifndef THINGBOOT_SDK_TYPES_H
#define THINGBOOT_SDK_TYPES_H

#include <cstdint>
#include <string>
#include <functional>

#define THINGBOOT_SDK_NAME "esp-idf"
#define THINGBOOT_SDK_VERSION "1.30.6"
#define THINGBOOT_SDK_INTERNAL ""

#include <ThingBootSDK/Enums.h>
#include <ThingBootSDK/Errors.h>

// 外设最大数量（ESP32 系列固定为 8）
#define BTN_MAX     8
#define LED_MAX     8

// ROM 配置映射最大项数（256 个；多路控制器类产品需要，与 Arduino ESP32 统一，见 uni-kzq）
#define ROM_DEVICE_MAX 256

class ThingBootDeviceImpl;

#endif
