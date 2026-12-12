# MC02 USB 裁判 API

MC02 通过 USB NCM 为 NUC 提供本地裁判状态、配置与实时事件。新设备默认使用 WiFi，操作员在 OLED 的普通设置菜单中选择 `API Mode`，用实体确认键二次确认。比赛区域的同一页面只显示状态。

## 设备与 NUC

| 项目 | 配置 |
| --- | --- |
| MC02 的 `usb0` | `192.168.77.1/30` |
| NUC | USB NCM 接口启用 IPv4 DHCP。单地址池分配 `192.168.77.2/30`，租期 600 秒 |
| HTTP | `http://192.168.77.1:8080/api/v1` |
| WebSocket | `ws://192.168.77.1:8081/api/v1/ws` |
| 持久模式 | `/etc/robomaster/config/api_mode`，单行 `0` 或 `1` |

部署环境需安装持久启用的 NCM 和 `udhcpd` 配置。MC02 Maintenance 升级包为支持的启动配置安装这两项。两端通过 USB 建立点对点链路，DHCP 不下发默认网关和 DNS。整机断电验收时，检查下一次启动能否恢复 USB 链路和 DHCP 租约。NUC 接口名由操作系统分配。

OLED 首页显示 `MC02` 字标和顶部 USB/API 状态。有模块异常时，字标缩小放在左侧，右侧显示异常数量，底部滚动显示当前模块的故障详情。用上下键切换异常模块。首次配置提示优先显示。首页短按确认进入实时数据页，页首显示 USB IP 与 HTTP、WebSocket 端口。USB 未就绪时显示 `IP --`。首页长按确认进入功能设置，菜单末尾的 `API Mode` 用于切换模式。

USB 的 `UP` 表示设备接口已就绪并配置固定地址。API 的 `ON` 表示双端口均开始监听。冷启动或拔线时，已启用的 API 显示 `WAIT`，本地计分和下游协议继续运行。端口监听失败显示 `ERR`。确认切回 WiFi 后，显示 5 秒倒计时并重启应用。

## 客户端契约

REST 请求和响应使用 JSON。写请求使用 `Content-Type: application/json`，请求体最多 8 KiB。所有端点以 [OpenAPI](docs/API_REFERENCE.json) 为准，同一文件可从 `GET /api/v1/docs` 读取。

```sh
curl http://192.168.77.1:8080/api/v1/status/summary
```

- HP 支持更新 `current` 和 `max`。当前 HP 属于进程状态，最大 HP 写入机器人配置。手动扣分要求客户端为每次操作提供唯一 `Idempotency-Key`，64 字节以内。重试缓存保留本次进程最近 64 个键。进程重启或超出窗口后，NUC 先读取状态再决定是否重新提交。
- 配置 PUT 只应用提供的字段。射击通道和装甲条目由 `channel` 或 `index` 指定。活跃类型的热配置在保存后应用，待重启的身份同时原子写入现有 `param.dat`。切换机器人类型后加载该类型自己的配置记录。GET 的 `pending_identity` 展示等待重启的值。
- `POST /lights/channel` 用 `{channel,r,g,b}` 设置颜色，用 `{channel,action:"release"}` 释放。断线时保留设色，高优先级裁判指示可暂时接管。状态中的 `manual_dispatched` 来自灯光管理器，物理显示由真机联调确认。

WS 建连先发送 `hello`，随后发送 10 Hz `telemetry`。NUC 每 3 秒发标准 WS Ping，服务端在 10 秒未收到 Ping 时关闭连接。断线后按 1、2、4、8 秒指数退避，最多 30 秒。重连后重新获取摘要，必要时读取最近 100 条装甲记录。遥测允许合并过时帧，持续积压时设备关闭该客户端，业务线程继续处理。

| 消息 | `data` |
| --- | --- |
| `hello` | `version`、`robot_id`、`robot_type`、`api_mode`、`capabilities` |
| `telemetry` | 工作模式、区域、HP、三路热量、供电状态、在线与故障模块数量 |
| `armor_hit` | 板位、板号、类型、原始击打读数、实际扣除量、结算前后 HP |
| `shooter_violation` | 裁判规则标记、通道、热量和阈值、扣分、结算前后 HP |
| `power_violation` | 超限扣分百分比、扣分、结算前后 HP |
| `work_mode_changed` | `old_mode`、`new_mode`、`area`、`source` |
| `module_offline` | 模块 `id`、`name` |
| `log` | `level`、`module`、`message`，设备转发 WARN 及以上文本 |
| `goodbye` | 正常关闭前发送，数据为空对象 |

消息含 `session`、`seq` 和 Unix 毫秒 `timestamp`。同一进程内用 `seq` 判断顺序。单播欢迎消息和丢弃的遥测可导致单个连接观察到跳号。开机未校时的设备以 `session` 和 `seq` 为准。

## 构建与验收

```sh
bin/build-app --all
bin/test-app
```

设备侧应用为 `build/app/mips/wifiapp_v2`。Mongoose 和 cJSON 静态链接到应用。使用 `-DRM_ENABLE_HTTP_API=OFF` 可构建仅 WiFi 版本。保留上一个可运行应用和设备原有的 NCM 启动配置作为回滚基线。发布状态与验收缺口见 [交付记录](docs/FINAL_DELIVERY.md)。
