# MC02 USB 裁判 API

MC02 通过 USB NCM 为 NUC 提供本地裁判状态、配置与实时事件。没有保存模式配置时，重建版应用默认进入 API Mode。操作员可在 OLED 的普通设置菜单中选择 `API Mode`，用实体确认键二次确认切换设备模式。比赛区域的同一页面只显示状态。

## 设备与 NUC

| 项目 | 配置 |
| --- | --- |
| MC02 的 `usb0` | `192.168.77.1/30` |
| NUC | USB NCM 接口启用 IPv4 DHCP。单地址池分配 `192.168.77.2/30`，租期 60 秒 |
| HTTP | `http://192.168.77.1:8080/api/v1` |
| WebSocket | `ws://192.168.77.1:8081/api/v1/ws` |
| 持久模式 | `/etc/robomaster/config/api_mode`。`0` 使用 WiFi，`1` 或文件缺失时使用 API Mode |

部署环境需安装持久启用的 NCM 和 `udhcpd` 配置。MC02 Maintenance 升级包为支持的启动配置安装这两项。两端通过 USB 建立点对点链路，DHCP 不下发默认网关和 DNS。整机断电验收时，检查下一次启动能否恢复 USB 链路和 DHCP 租约。NUC 接口名由操作系统分配。

OLED 首页显示 `MC02` 字标和顶部 USB/API 状态。有模块异常时，字标缩小放在左侧，右侧显示异常数量，底部滚动显示当前模块的故障详情。用上下键切换异常模块。首次配置提示优先显示。首页短按确认进入实时数据页（`RealTimeDataPage`）。启用 API Mode 时，第一页顶部显示 USB IP 与 HTTP、WebSocket 端口，USB 未就绪时显示 `IP --`。WiFi 模式下省略此栏。首页长按确认进入功能设置，菜单末尾的 `API Mode` 用于切换模式。

USB 的 `UP` 表示设备接口已就绪并配置固定地址。API 的 `ON` 表示双端口在 `0.0.0.0` 监听，USB 接口状态只用于 OLED 显示。端口监听失败显示 `ERR`。确认切回 WiFi 后，显示 5 秒倒计时并重启应用。

## 客户端契约

REST 请求和响应使用 JSON。写请求使用 `Content-Type: application/json`，请求体最多 8 KiB。所有端点以 [OpenAPI](docs/API_REFERENCE.json) 为准，同一文件可从 `GET /api/v1/docs` 读取。

```sh
curl http://192.168.77.1:8080/api/v1/status/summary
```

- `PUT /api/v1/game/work-mode` 直接更新裁判工作模式。发送 `{"mode":1}` 立即进入离线模式，实际状态由响应中的 `work_mode` 返回。
- `PUT /api/v1/game/hp` 在内存中更新 `current` 和 `max`。仅降低上限时，当前 HP 会同步限制在新上限内。手动扣分可选用最多 64 字节的 `Idempotency-Key` 去重，进程缓存最近 64 个键。
- 配置 PUT 只应用提供的字段。射击通道和装甲条目由 `channel` 或 `index` 指定。活跃类型的热配置在保存后应用，待重启的身份同时原子写入现有 `param.dat`。切换机器人类型后加载该类型自己的配置记录。GET 的 `pending_identity` 展示等待重启的值。
- `POST /lights/channel` 用 `{channel,r,g,b}` 接管通道颜色，用 `{channel,action:"release"}` 恢复裁判灯效。`manual_dispatched` 表示灯光管理器已下发设色命令。
- 装甲击打事件中的 `armor_type` 对应：`1` 为 17mm 弹丸，`2` 为 42mm 弹丸，`3` 为物理撞击/手敲。大疆原厂 AM02/AM03 装甲板固件在板端对不同类型设置了独立冷却：弹丸击打（`1`/`2`）冷却约 30 ms；撞击/手敲（`3`）冷却硬编码为 2000 ms（冷却期内装甲板不向 MC02 上报 `0x1000` 帧）。因此手敲同一块装甲板做测试时，需间隔 > 2 秒（或交替敲击不同编号装甲板）；高频连击需使用弹丸击打测试。

WS 建连先发送 `hello`，随后发送 10 Hz `telemetry`。NUC 每 3 秒发标准 WS Ping，服务端在 10 秒未收到 Ping 时关闭连接。重连退避最多 5 秒。遥测允许合并过时帧，持续积压时设备关闭该客户端，业务线程继续处理。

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

消息含 `seq` 和 Unix 毫秒 `timestamp`。用 `hello.seq` 初始化当前连接的序号，再用递增的广播序号判断消息顺序。慢客户端可能观察到遥测跳号。

## 构建与验收

```sh
bin/build-app --all
bin/test-app
```

设备侧应用为 `build/app/mips/wifiapp_v2`。Mongoose 和 cJSON 静态链接到应用。使用 `-DRM_ENABLE_HTTP_API=OFF` 可构建仅 WiFi 版本。保留上一个可运行应用和设备原有的 NCM 启动配置作为回滚基线。发布状态与验收缺口见 [交付记录](docs/FINAL_DELIVERY.md)。
