#ifndef THINGBOOT_SDK_MESH_H
#define THINGBOOT_SDK_MESH_H

class ThingBootDevice;

class ThingBootMesh {
private:
    ThingBootDevice* _device;

public:
    ThingBootMesh(ThingBootDevice* device = nullptr) : _device(device) {}

    // 当前主设备 ID（只读，平台为绑定关系权威源）
    uint32_t getMasterID();

    // 蓝牙直接可达且未过期的设备 ID 数组，不包含 MAC 或多跳设备
    JSONVar nearby();

    // BLE 网关扫描：seconds=0 停止，seconds=1 持续扫描，ttl=1 仅直连
    // 非阻塞，ERR_OK 仅表示已接受；结果通过 child_found 事件上报
    uint16_t scan(uint32_t seconds, uint8_t ttl = 1);

    // 以下参数仅运行期有效，不写 ROM；非法范围返回 ERR_SYSTEM_VALUE_NULL
    // 广播间隔；每片使用一个有限广播过程，完成后才允许下一片
    uint16_t setAdvertiseInterval(uint16_t minMs, uint16_t maxMs);
    // 分片最小起始间隔；实际发送还会等待上一次 ADV_COMPLETE
    uint16_t setFragmentInterval(uint16_t ms);
    uint16_t setRetry(uint8_t rounds, uint16_t delayMs);
    uint16_t setNearbyTimeout(uint16_t seconds);
};

#ifdef TBD_MESH_TEST
extern "C" bool tb_ble_mesh_test_fragment(uint32_t src, uint32_t dst, uint8_t session,
    uint8_t part, uint8_t total, const void* data, uint8_t len);

struct TbMeshTestFaultState {
    uint64_t part_mask;
    uint8_t part_drops;
    uint8_t ack_drops;
    uint32_t part_hits;
    uint32_t ack_hits;
    bool armed;
    bool active;
    uint8_t part_remaining[64];
};

// bit0 对应 part0；选中的每个分片分别抑制 part_drops 次，ack_drops 独立抑制真实 ACK。
// 被抑制的调用对原状态机表现为已发送，以形成真实缺片/重试；state 返回逐片剩余次数和命中计数。
// 分片故障仅影响下一条真实长消息并在会话结束失效；ACK 故障在次数耗尽或所属 TX 会话结束时失效。
extern "C" bool tb_ble_mesh_test_fault(uint64_t part_mask, uint8_t part_drops, uint8_t ack_drops);
extern "C" TbMeshTestFaultState tb_ble_mesh_test_fault_state();

// pause=true 暂停底层 Mesh discovery，false 恢复；返回 0 表示操作成功
extern "C" int tb_ble_mesh_test_discovery(bool pause);
#endif

#endif
