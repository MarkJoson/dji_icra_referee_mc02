# Phase 3 实施计划：WebSocket 实时推送

## 目标
实现 WebSocket 实时数据推送功能，包括周期性遥测和事件驱动推送。

## 前置条件
- ✅ Phase 1 完成（HTTP 服务器）
- ✅ Phase 2 完成（REST API）
- ✅ WebSocket 升级处理已实现

---

## 任务分解

### Task 3.1: WebSocket 连接管理 ⏰ 已完成
**状态：** ✅ Phase 1 中已实现

**已有功能：**
- WebSocket 升级处理（/ws 端点）
- 连接/断开日志
- 客户端计数功能

---

### Task 3.2: 定时遥测推送 ⏰ 1天
**负责人：** 我  
**文件：** `app/src/api/api_server.c`

**实现内容：**
1. 完善 `ws_telemetry_timer()` 回调函数
2. 构建遥测 JSON 数据
3. 广播给所有 WebSocket 客户端
4. 10Hz 推送频率

**数据内容：**
```json
{
  "type": "telemetry",
  "timestamp": 1234567890,
  "data": {
    "work_mode": 2,
    "current_hp": 500,
    "max_hp": 500,
    "shoot_heat": [0, 0, 0],
    "modules_online": 15
  }
}
```

---

### Task 3.3: 事件驱动推送 ⏰ 1天
**负责人：** 我  
**文件：** 多个模块文件

**需要修改的位置：**
1. `armor_ir.c` - 装甲板击打事件
2. `game_mon.c` - 射击违规事件
3. `power_shooter.c` - 功率超限事件

**推送条件：**
- API 模式已启用
- WebSocket 客户端已连接
- 事件发生时立即推送

**数据格式：**
```json
{
  "type": "armor_hit",
  "timestamp": 1234567890,
  "data": {
    "slot": 0,
    "damage": 50.0,
    "armor_id": 1
  }
}
```

---

## 实施顺序

1. **Task 3.2：** 实现定时遥测推送（1 小时）
2. **Task 3.3：** 实现事件驱动推送（1 小时）
3. **测试验证：** WebSocket 客户端测试（30 分钟）

---

## 验收标准

### Task 3.2 验收
- [ ] 10Hz 遥测推送工作
- [ ] 多客户端都能收到
- [ ] JSON 格式正确
- [ ] 编译无错误

### Task 3.3 验收
- [ ] 装甲板击打实时推送
- [ ] 射击违规实时推送
- [ ] 推送延迟 < 50ms
- [ ] 不影响原有逻辑

---

现在开始实施 Task 3.2。
