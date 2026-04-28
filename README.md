# ESP32 Wi-Fi 配网门户

这是一个基于 ESP-IDF 的 ESP32-S3 Wi-Fi 配网工程。程序启动后会先尝试使用 NVS 中已保存的 Wi-Fi 凭据直连；如果连接失败或没有保存过网络信息，则启动 AP 配网门户，通过网页完成 Wi-Fi 配置。连接成功后会自动关闭门户，并可选启动 NTP 时间同步。

## 功能

- 支持 AP 配网热点和网页配置 Wi-Fi
- 支持将 Wi-Fi 凭据保存到 NVS
- 启动时优先尝试 STA 直连，失败后回退到配网模式
- 通过自定义 DNS 服务器实现门户重定向
- 连接成功后自动关闭 AP / DNS / HTTP 服务
- 支持连接成功后自动进行 NTP 时间同步

## 工程结构

- `main/main.c`：应用入口，只负责初始化并启动 `wifi_portal`
- `components/wifi_portal/`：核心配网组件，包含 HTTP 门户和嵌入的 `index.html`
- `components/dns_server/`：用于配网页面跳转的自定义 DNS 服务器
- `components/ntp_time/`：NTP 时间同步相关功能

## 环境要求

- ESP-IDF 5.5.x
- 目标芯片：ESP32-S3
- 推荐使用 VS Code 的 ESP-IDF 扩展，或直接使用 ESP-IDF 命令行工具

## 编译与烧录

在 ESP-IDF 环境准备好之后，可以直接构建并烧录：

```bash
idf.py set-target esp32s3
idf.py build
idf.py -p COMx flash monitor
```

如果你在 VS Code 中开发，也可以直接使用 ESP-IDF 扩展里的 Build、Flash 和 Monitor。

## 默认配置

当前主入口里的默认配置位于 `main/main.c`：

- AP 前缀：`ESP32S3_WIFI`
- 最大连接数：`4`
- 连接成功后启动 NTP：`true`

如果需要修改热点名称、密码、信道或连接数，直接编辑 `main/main.c` 中的 `wifi_portal_config_t` 即可。

## 运行流程

1. 上电后调用 `wifi_portal_start()`
2. 如果 NVS 中存在可用 Wi-Fi 信息，先尝试 STA 直连
3. 直连失败后启动 AP 配网页面
4. 用户在网页中提交 Wi-Fi 信息后，设备尝试连接路由器
5. 连接成功后关闭门户服务，并按配置启动 NTP

## 常见修改点

- 修改 AP 前缀、连接数、是否启用 NTP：`main/main.c`
- 修改网页 UI：`components/wifi_portal/index.html`
- 调整门户逻辑：`components/wifi_portal/`

## 相关 API

`wifi_portal` 组件对外提供的主要接口包括：

- `wifi_portal_start()`
- `wifi_portal_stop()`
- `wifi_portal_get_state()`
- `wifi_portal_status_string()`

如果你想把这个工程继续扩展成更完整的设备配网方案，可以在 `wifi_portal` 基础上再增加设备信息展示、OTA 更新入口或更多的联网状态页。
