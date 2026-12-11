# 位语义推断（Bit Semantics）

对 `app/src` 中遗留的裸十六进制常量逐项推断的含义。命名常量与注释已落
入源码（`rm/domain/module_bits.h`、`rm/proto/cmd_ids.h`、`rm/domain/
game_state.h` 及各模块头部注释块）；本文件是推断依据的汇总。

## 1. 模块 64 位掩码（module_bits.h）

`game_state.module_inuse_mask / module_online_mask`、`robot_cfg.vital_hi/lo`、
`light_mgr` 离线扫描共享同一语义：**位 i = 模块编号 i**（模块编号表见
`sysparam.c k_module_names` 与 `rm_transform_idx_to_module_type`）：

| 位 | 模块 | 线上模块类型 (wire type) |
|---|---|---|
| 0 | LightInd 主控灯板 | 0x05 |
| 1..10 | Armor0..9 装甲板 | 0x02, sub 0..9 |
| 11..13 | SpeedMon0..2 测速 | 0x03, sub 0..2 |
| 14 | RFID | 0x04 |
| 15 | Camera | 0x06 |
| 16 | Locator | 0x0e |
| 17 | PowerMgr | 0x0f |
| 18 | CapMgr | 0x10 |
| 19..25 | ExtA0..6 | 0x20, sub 0..6 |
| 26..28 | ExtB0..2 | 0x21, sub 0..2 |
| 29..31 | ExtC0..2 | 0x22, sub 0..2 |
| 32 | Server（裁判系统服务器） | 0x80 |

### 1a. 工作配置表 → vital 掩码（robot_cfg.c）

`rc->work[5..7]`（0x1202 线上配置镜像）按组展开：

| 配置位 | 模块组 |
|---|---|
| w[5] bit0-1 | Armor0..9（0x7FE） |
| w[5] bit4 | SpeedMon0 + SpeedMon2（0x2800） |
| w[5] bit5 | SpeedMon1（0x1000） |
| w[5] bit7 | RFID（0x4000） |
| w[5] bit6 | Camera（0x8000） |
| w[5] bit3 | PowerMgr（0x20000） |
| w[5] bit2 | LightInd（1） |
| w[6] bit0 | Locator（0x10000） |
| w[6] bit2 | CapMgr（0x40000） |
| w[6] bit6 | ExtA0..6（0x3F80000） |
| w[7] bit2 | ExtB0..2（0x1C000000） |
| w[7] bit5 | ExtC0..2（0xE0000000） |

### 1b. 6 字节模块数量配置 → in-use 掩码（game_state.c）

`rm_robot_cfg_get_module_num` 的 6 字节按组计数展开，每组置一段连续位：

| 配置字段 | 含义 |
|---|---|
| b0[3:0]+b0[7:4] | Armor 总数（钳到 10，置位 1..10） |
| b1[3:0] | 从位 0 起的模块数（LightInd+装甲） |
| b1[5:4] | 从位 17 起的模块数（PowerMgr+CapMgr） |
| b1[7:6] | 0x40→SpeedMon0；0x80→SpeedMon0+SpeedMon2 |
| b2[1:0]==1 | SpeedMon1（位 12） |
| b2[3:2] | 从位 15 起的模块数（Camera+Locator） |
| b2[5:4] | 从位 14 起的模块数（RFID+Camera） |
| b2[7:6] | 从位 16 起的模块数（Locator+PowerMgr） |
| b4[1] | CapMgr 在位（位 18） |
| b4[5:3] | ExtA 数（位 19..25） |
| b5[1:0] | ExtB 数（位 26..28） |
| b5[4:3] | ExtC 数（位 29..31） |

## 2. 灯光效果位（light_mgr.c）

### 2a. `light_effect`（game_state.h，事件驱动）

| 位 | 含义 | golden 名 |
|---|---|---|
| 0x100000 | 17mm 装甲命中 | k_light_bit_armor_hit_17 |
| 0x200000 | 42mm 装甲命中 | k_light_bit_armor_hit_42 |
| 0x400000 | 寻找机器人 | k_light_bit_find_robot |
| 0x1000000 | 复活进度 | k_light_bit_revive |
| 0x2000000 | 罚下 | k_light_bit_kick_out |

### 2b. `server_light_effect`（game_state.h，比赛状态字 +0x10）

| 位 | 含义 |
|---|---|
| bit0-1 | 服务器灯光状态 0..4（golden `g_light_fx_state_param[5]` 的索引） |
| bit3 / bit5 / bit6 / bit7 / bit8 / bit10 / bit11 | 独立开关（见 2c） |

### 2c. 29 位效果掩码（effect mask = 描述符表列）

| 位 | 条件 | 列含义 |
|---|---|---|
| 1 | work_mode==0 | 对战中 |
| 2 | server bit3 | 服务器效果 |
| 3 | server bit10 | 服务器效果 |
| 4 | 任意射手热量超阈（L1） | 热量脉冲 |
| 5 | 任意射手速度过载（L2，600ms） | 热量衰减 |
| 6 | 任一模块离线 | 离线警示 |
| 7 | 全部在线且启用且 progress≠5 | 正常 |
| 8 | 未配置模块且 progress==5 | 结算空场 |
| 9 | 离线且 progress==5 | 结算离线 |
| 10 | 服务器状态 1/2 | |
| 11 | 服务器状态奇数 | |
| 12 | server bit7 | |
| 13 | 服务器状态 3 | |
| 14 | 42mm 命中（仅 work_mode≠0） | |
| 15 | 17mm 命中（仅 work_mode≠0） | |
| 16 | server bit6（限时白光，播完自清） | |
| 17 | 复活位 | |
| 18 | HP==0 | 阵亡 |
| 19 | server bit5 | |
| 20 | server bit8 | |
| 21 | （golden 计算未用；ch0 列为"强制全灭"告警） | |
| 22 | 寻找机器人 | |
| 23 | 灯光管理器关闭（闪灭告警，优先级 -1） | |
| 24 | IR 接收闪烁（两拍自清） | |
| 25 | 弹道测试 | |
| 26 | 罚下 | |
| 27 | server bit11（仅哨兵/步兵2：白光） | |
| 28 | 潜伏状态 1 | |

### 2d. `shooter_fx_mask`（6 位）

- 位 `2*i`（L1）：射手 i 热量超阈（每轮由 game state 重算）。
- 位 `2*i+1`（L2）：射手 i 速度超阈发光，0x1200 事件置位、600ms
  stimer 自清。
- 0x15 = L1 任意（位 0/2/4）；0x2A = L2 任意（位 1/3/5）。

### 2e. 告警优先级（描述符表，无符号比较）

0xFFFFFFFE(-2) 强制全灭 > 0xFFFFFFFF(-1) 闪灭（关闭） > 0xFFFFFFFD(-3)
寻找机器人 > 0xFFFFFFFC(-4) IR 闪烁 > 0xFFFFFFFB(-5) 弹道测试 >
0xFFFFFFFA(-6) 罚下 > 普通优先级 0x00..0x17。

## 3. 装甲/IR（armor_ir.c、game_mon.c）

### 3a. IR 消息头（负载 +4 的 BE32 字）

`[module_id 14b][保留 10b][方向 8b]`；golden：
`module_id = hdr_be >> 18`，`direction = hdr_word >> 24`
（0 = 比对/存储，1 = CRC 校验）。

### 3b. 命中上报字（线上 BE32）

`[装甲类型 8b][伤害 BE16][射手号 5b]`。原代码将 LE 伤害写入后交换中间
两字节；重构为直接字节布局（完全等价）。0x03 装甲类型掩码，
0x1F 射手号掩码。

### 3c. 装甲配置字（frame[8..9] BE16 << 16）

`[接收方 id 8b][模块类型 3b][配置序号 5b]`。

### 3d. IR 编码字

低 24 位为编码，高 8 位为 CRC。

## 4. 学生端口（student_if.c）

0x1800 子命令 0x0301 的转发端口：

- 红方机器人 1..20：0x0101..0x0106（本地别名 0x65..0x78）
- 蓝方机器人 101..120：0x0165..0x016A
- 图传（VT）端口：0x100..0x104、0x110；0x200..0x2FF 为直通区间

0x0206 事件码：0x10 重要模块离线、0x20 超速、0x30 热量超 2 倍阈、
0x40 功率缓冲耗尽、0x50 事件类 3 基址。

## 5. 线上命令字（cmd_ids.h，语义名）

命名来源（按权威度排序）：
1. **裁判系统服务端源码**（`服务端/RoboMaster_Source/RMServer/Proto/
   RobotProtoIDConvertor.cs`）：0x0000-0x00FF 段 + 0x1416/0x1500/
   0x1A07/0x1A08 的服务端消息名；
2. **模块固件**（`RE_Modules/projects/am`，装甲板模块侧）：0x1000
   （攻击上报）、0x1010/0x1011（UID）、0x1017-0x1019（配置）等；
3. **MC02 自身 handler**（module_mon/game_mon/student_if/…）。

| 命令字 | 语义名 | 含义 |
|---|---|---|
| 0x0002 | GAME_CONTROL | 裁判系统控制子命令（复活/罚下/电源…，服务端: RobotControlAck） |
| 0x0021 | ROBOT_LOGIN | 机器人登录（服务端: RobotLoginAck） |
| 0x0023 | CFG_TAB | 机器人配置表更新（服务端: ConfigTabAck） |
| 0x0024 | GAME_STATE_SYNC | 比赛状态字（进度/血量/服务器灯光效果，服务端: RobotDataSyncAck） |
| 0x0028/0x002A | TIME_SYNC(_ALT) | 学生端时间同步（服务端链: RobotResultAck / ServerToExt） |
| 0x002F | MODULE_LIFE | 模块生命请求（服务端: CMD_MoudleLifeReq） |
| 0x0030 | COMM_TEST | 通信测试（服务端: CommunicationTest；MC02 自动测试请求） |
| 0x0031/0x0032 | SET/GET_MARK_TIMESTAMP | 标记时间戳读写（装甲链路: 保存/上报攻击数据） |
| 0x0037 | NTP_SERVER_IP | NTP 服务器 IP（服务端: NtpServerIpAck） |
| 0x0038 | LURK_MODE_SET | 潜伏模式设置（服务端: LurkModeSet） |
| 0x0080 | QUERY_INFO | 查询信息（服务端: QueryInfo；MC02: 版本信息） |
| 0x0085 | APP_UPDATE_MODE | 进入升级模式 |
| 0x0091/92/93/94/99 | TEST_DELAY_* | 时延测试（服务端: TestTimeDelayDownData/Complete/Ack/Record/EnvData） |
| 0x00E1..0x00EF | AUTOTEST_REQ_1..8 | 自动测试各阶段请求；偶数 AUTOTEST_REPLY_* 为应答，0x00E0 为观测推送 |
| 0x0100/01/02 | SERVERTEST_REPORT/CFG/CFG_ACK | 服务器测试 |
| 0x0103/04/05/06 | LINKTEST_PROBE/ECHO(_BIG) | 协议链路测试（golden k_link_test_cmd_*；105/106 为大包） |
| 0x1000 | ARMOR_HIT | 装甲板命中上报（am: attack report） |
| 0x1010/0x1011 | ARMOR_CPUID_REQ/REPORT | 装甲板 UID 请求/上报（am: uid/match_uid） |
| 0x1017/18/19 | ARMOR_CFG_SEND/RESET/STATUS | 装甲配置写入/复位/状态（am: thresholds/report/心跳） |
| 0x1200 | SHOOTER_DETECT | 射击检测上报 |
| 0x1202 | ROBOT_CFG | 机器人配置上报 |
| 0x1203 | IMU_CALIB | IMU/罗盘校准启停 |
| 0x1204 | ROBOT_POSE | 机器人位姿缓存（x,y,theta） |
| 0x1300/01/03/04/05 | VTM_* | 图传频道设置(v0/v1)/获取(2018/2019)/检测 |
| 0x1401/04/06/07 | SET/GET_WIFI_MAC、SET/GET_COUNTRY_CODE | 系统查询 |
| 0x1408-0x140F | ATSHA_* / GET_ROOTFS_VERSION | 安全芯片服务 |
| 0x1410/11/12/13 | UI_PAGE_QUERY/ENTER(_REPLY) | UI 页面导航 |
| 0x1414 | SERVER_TEST | 服务器测试子命令 |
| 0x1416 | BUFF_INFO | 增益信息（服务端: CMD_RobotBuffInfoAck） |
| 0x1418 | UI_LANG_BLOCK | 动态语言文字块 |
| 0x1419 | VTM_TAB_UPDATE | VTM 表更新 |
| 0x1500 | ENV_HEARTBEAT | 环境心跳（服务端: EnvHeartBeatReq；am 视为地址分配） |
| 0x1502 | LIGHT_FORWARD | 灯光指令转发 |
| 0x1600/0x1700 | GAME_STATUS/GAME_START | 比赛状态/比赛开始 |
| 0x1800/0x1801 | STUDENT_CMD/STUDENT_UI | 学生端交互（服务端: CustomDataReq） |
| 0x1802/03/04/05/06/07/08 | POWER_*、SWITCH_CURRENT、MODULE_STATE | 电源管理/模块状态 |
| 0x1A07/0x1A08 | CAP_INFO/CAP_RT_INFO | 电容信息推送（服务端: CAP_PushCAPInfo/RTInfo） |
| 0x39A0 | UI_MENU_DATA | UI 菜单数据 |
| 0xFFFF | WILDCARD | 全话题通配 |

仅发送命令（灯光 0x1154-0x1162、定位 0x1705/0x1706、机器人信息
0x2001/0x2002 等）同表见 cmd_ids.h 的 sent-only 段。

## 6. 其它

- 0x52（82）：错误码致命阈值——超过即为"模块不可用"故障（0xFF =
  无错误码），灯光管理器据此把模块从离线计数中剔除。
- 0x13（19%）：HP 百分比高于此值即清除复活灯光位。
- 0xFFFF（game_mon）：比赛控制命令"参数缺省"哨兵。
- 0x8000/0x80000000：int16/int32 符号位（gm_sext16/gm_sra16 的
  MIPS 符号扩展复刻）。
- 0xFFFFFFFF：定时器"无截止"哨兵（已统一为 UINT32_MAX）。
- 0xDC000000：0x1160 复活进度载荷的固定字。
- 0x64（100）：队伍/敌方调暗色（R 或 G 通道 = 0x64）。
- UI 动作码：高字节 = 页面（0x100 机器人 ID … 0x1400 自定义页），
  低字节 = 选中项。
