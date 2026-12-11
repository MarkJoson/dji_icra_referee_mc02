# Phase 2 实施计划：REST API 实现

## 目标
实现 12 个 REST API 端点的具体业务逻辑，使其能够读取/控制裁判系统状态。

## 前置条件
- ✅ Phase 1 完成
- ✅ HTTP 服务器运行正常
- ✅ 路由分发器工作

---

## 任务分解（并行执行）

### Task 2.1: 状态查询 API（只读）⏰ 1-2天
**负责人：** 我  
**文件：** `app/src/api/api_handlers.c`

**端点清单：**
1. `GET /api/v1/status/summary` - 状态摘要
2. `GET /api/v1/game/state` - 详细游戏状态
3. `GET /api/v1/armor/hits/recent` - 最近击打记录
4. `GET /api/v1/modules/status` - 模块状态列表

**技术要点：**
- 使用 cJSON 构建响应
- 调用 game_state/armor_ir/module_mon 的 getter
- 注意线程安全（已有锁）
- 返回 application/json

---

### Task 2.2: 游戏控制 API（读写）⏰ 1-2天
**负责人：** 我  
**文件：** `app/src/api/api_handlers.c`

**端点清单：**
1. `PUT /api/v1/game/work-mode` - 切换工作模式
2. `PUT /api/v1/game/hp` - 设置血量
3. `POST /api/v1/game/damage` - 施加伤害
4. `PUT /api/v1/shooter/limits` - 设置射击限制

**技术要点：**
- 解析 JSON 请求体（cJSON_Parse）
- 参数验证（范围检查）
- 调用 setter 函数
- 返回成功/失败状态

---

### Task 2.3: 配置与灯效 API（读写）⏰ 1-2天
**负责人：** 我  
**文件：** `app/src/api/api_handlers.c`

**端点清单：**
1. `GET /api/v1/config/robot` - 获取配置
2. `PUT /api/v1/config/robot` - 更新配置
3. `PUT /api/v1/lights/effect` - 设置灯效位
4. `POST /api/v1/lights/channel` - 控制灯光通道

**技术要点：**
- 配置序列化/反序列化
- 区分立即生效 vs 需重启
- 灯效控制调用 light_mgr
- 配置持久化

---

## 实施顺序

由于我是单人执行，按以下顺序实施：

1. **Day 1 上午：** Task 2.1（状态查询 API）
2. **Day 1 下午：** Task 2.2（游戏控制 API）
3. **Day 2：** Task 2.3（配置与灯效 API）

---

## 通用实现模式

### GET 端点模板
```c
void rm_api_handle_get_xxx(struct mg_connection *c,
                           struct mg_http_message *hm,
                           rm_api_server_t *srv)
{
    cJSON *root = cJSON_CreateObject();
    
    // 读取状态
    int value = rm_xxx_get_value(srv->xxx);
    cJSON_AddNumberToObject(root, "value", value);
    
    // 发送响应
    char *json = cJSON_PrintUnformatted(root);
    mg_http_reply(c, 200, "Content-Type: application/json\r\n", "%s\n", json);
    
    free(json);
    cJSON_Delete(root);
}
```

### PUT/POST 端点模板
```c
void rm_api_handle_put_xxx(struct mg_connection *c,
                           struct mg_http_message *hm,
                           rm_api_server_t *srv)
{
    // 解析 JSON
    cJSON *root = cJSON_Parse(hm->body.ptr);
    if (root == NULL) {
        mg_http_reply(c, 400, "", "{\"error\":\"Invalid JSON\"}\n");
        return;
    }
    
    // 获取参数
    cJSON *value_item = cJSON_GetObjectItem(root, "value");
    if (!cJSON_IsNumber(value_item)) {
        mg_http_reply(c, 400, "", "{\"error\":\"value required\"}\n");
        cJSON_Delete(root);
        return;
    }
    
    // 执行操作
    rm_xxx_set_value(srv->xxx, value_item->valueint);
    
    cJSON_Delete(root);
    mg_http_reply(c, 200, "", "{\"status\":\"success\"}\n");
}
```

---

## 验收标准

### Task 2.1 验收
- [ ] 4 个 GET 端点返回正确 JSON
- [ ] 数据与实际状态一致
- [ ] curl 测试通过

### Task 2.2 验收
- [ ] 4 个 PUT/POST 端点工作
- [ ] 参数验证正确
- [ ] 状态变更生效

### Task 2.3 验收
- [ ] 配置读写正确
- [ ] 灯效控制可见
- [ ] 配置持久化工作

---

## 时间表

| 时间 | 任务 | 预计完成 |
|------|------|---------|
| Day 1 上午 | Task 2.1 | 4 个 GET 端点 |
| Day 1 下午 | Task 2.2 | 4 个 PUT/POST 端点 |
| Day 2 | Task 2.3 | 4 个配置/灯效端点 |

**总计：** 1-2 天

---

## 下一步

现在开始实施 Task 2.1：状态查询 API
