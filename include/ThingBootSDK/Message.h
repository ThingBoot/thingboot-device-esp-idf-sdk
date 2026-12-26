#ifndef THINGBOOT_SDK_MESSAGE_H
#define THINGBOOT_SDK_MESSAGE_H

class ThingBootDevice;

#define MQTT_PAYLOAD_MAX_LENGTH 1024
#define MQTT_TOPIC_MAX_LENGTH 128
#define MQTT_PACKET_BUFFER_SIZE (MQTT_PAYLOAD_MAX_LENGTH + MQTT_TOPIC_MAX_LENGTH + 5)

class ThingBootMessage {
private:
    ThingBootDevice* _device;

public:
    ThingBootMessage(ThingBootDevice* device = nullptr) : _device(device) {}

    // 生成消息 ID（mid，8 位），与 SDK 内部同规则（md5 居中截 8 位），
    // 用于 publishMessage 的 mid 参数及消息关联
    // Generate a message ID (mid, 8 chars) with the same rule as the SDK
    // internals, for the mid parameter of publishMessage and message correlation
    std::string mid();

    // 向平台发布消息并返回错误枚举；Payload 最大 1024B，主题最大 128B。
    // data 为 undefined 时省略 data 字段，null 时显式发送 null。
    // 其他失败通过 onDebug 输出原因；reportEvent/reportState/replyMessage 仍返回 bool。
    uint16_t publishMessage(SYS_TOPIC topic, std::string mid, JSONVar data, uint32_t device = 0);
    uint16_t publishMessage(SYS_TOPIC topic, JSONVar data, uint32_t device);
    uint16_t publishMessage(SYS_TOPIC topic, JSONVar data);
};

#endif
