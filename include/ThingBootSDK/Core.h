// 获取 SDK 版本号
// Get SDK version string
std::string getVersion();

// 获取系统信息
// Get system information
JSONVar getSystemInfo();

// 获取设备 ID
// Get device ID
uint32_t getDeviceID();

// 获取工作台 ID
// Get bench ID
uint32_t getBenchID();

// 设置工作台 ID
// Set bench ID
uint32_t setBenchID(uint32_t benchID);

// 获取网关设备 ID
// Get gateway device ID
uint32_t getGatewayID();

// 获取时区
// Get timezone
std::string getTimezone();

// 设置时区
// Set timezone
uint16_t setTimezone(const char* timezone);

// 获取当前实际生效模式；运行期 setMode() 的下次启动请求不会改变本值
// Get the currently active mode; a post-setup setMode() request does not change it before restart
std::string getMode();

// 设置期望运行模式。setup() 前调用时本次初始化生效；setup() 开始后调用时仅下次启动生效，
// 不修改当前模式或子系统，也不自动重启；重启时机由开发者自行决定
// Set the requested mode. Before setup(), it applies to this initialization. Once setup() starts,
// it applies only on the next boot, leaves the active mode/subsystems unchanged, and never auto-restarts
uint16_t setMode(const char* mode);

// 重启设备；是否及何时重启由开发者决定
// Restart the device; the application decides whether and when to restart
uint16_t restart(uint32_t delay_ms = 0);

// 延时指定毫秒数
// Delay for the specified milliseconds
void delay(uint32_t ms);

// 计算从某个 tb_millis() 时间点到当前时刻经过的毫秒数
// Calculate elapsed milliseconds since a given tb_millis() timestamp
uint32_t millElapsed(uint32_t since);

// 获取当前时间戳（秒）
// Get current timestamp in seconds
uint32_t getTimestamp();

// 获取当前时间戳（毫秒）
// Get current timestamp in milliseconds
uint64_t getTimestampMs();

// 获取格式化后的当前时间字符串
// Get formatted current time string
std::string getTimeString(const char* format = "%Y-%m-%d %H:%M:%S");

// 设置产品信息
// board（版型）必须用 TB_BOARD("...") 宏包裹传入，如 TB_BOARD("esp32dev")：
// 宏会把版型标记嵌入固件供云端上传时识别，setProduct 收到的仍是纯版型名。
// Set product information
// The board argument must be wrapped with TB_BOARD("..."), e.g. TB_BOARD("esp32dev")
uint16_t setProduct(const char* key, const char* secret,
    const char* board, const char* mcu, const char* firmware);

// 设置激活码（设备未激活时，注册激活接口的 code 参数；需在 setup() 前调用）
// Set activation code (the code parameter of the activation request for
// inactive devices; call before setup())
uint16_t setActiveCode(const char* code);

// 系统状态变化回调
// System state change callback
uint16_t onSystemStateChange(
    std::function<void(SYS_STATE current, SYS_STATE previous)> callback);

// 系统初始化进度变化回调
// System initialization progress change callback
uint16_t onSystemProgress(
    std::function<void(const char* desc, float progress)> callback);

// 设置调试日志回调
// Set debug log callback
uint16_t onDebug(
    std::function<void(const char* category, const char* message)> callback);

// 注册 OTA 状态回调。data 包含 state：begin=开始；progress=进行中（progress 为 0~100）；
// success=成功；failure=失败（error 为错误码，平台 JSON 错误原样保存在 response 中）。
// 嵌入式 OTA 仅接受固件文件，任意 HTTP 状态下的 JSON 响应均进入 failure。
// Register OTA state callback; JSON error responses are preserved in data.response.
uint16_t onOTA(
    std::function<uint16_t(JSONVar data)> callback);

// 系统初始化
// Initialize system
void setup();

// 系统主循环，需在 app_main 的任务循环中调用
// System main loop, call in the app_main task loop
void loop();
