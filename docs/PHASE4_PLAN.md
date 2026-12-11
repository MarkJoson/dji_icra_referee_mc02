# Phase 4 实施计划：WiFi 逻辑禁用

## 目标
在 API 模式下完全禁用 WiFi 相关操作，确保两种模式（API 模式 vs WiFi 模式）互不干扰。

---

## 需要修改的位置

### 1. game_state.c - WiFi 操作触发器
**函数：** `gs_call_wifi_type()`, `gs_call_wifi_ssid()`  
**修改：** API 模式下直接返回

### 2. sys_housekeep.c - 链路策略
**函数：** `rm_housekeep_link_allowed()`  
**修改：** API 模式下所有端口返回允许

### 3. game_mon.c - 服务器命令处理
**函数：** `gm_handle_game_status()`, `gm_handle_login()`  
**修改：** API 模式下记录但不执行

### 4. game_mon.c - 配置查询
**函数：** `gm_send_cfg_query()`  
**修改：** API 模式下跳过

---

## 实施步骤

**预计时间：** 30 分钟

---

现在开始实施。
