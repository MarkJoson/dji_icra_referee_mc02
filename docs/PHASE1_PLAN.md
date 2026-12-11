# Phase 1 实施计划

## 目标
实现 HTTP 服务器核心功能，使其能够启动、监听端口、处理基本的 HTTP 请求。

## 前置条件
- ✅ Phase 0 完成
- ⚠️ 第三方库已下载（mongoose, cJSON）
- ⚠️ CMakeLists.txt 已更新

## 任务分解

### 任务 1.1: HTTP 服务器主框架 ⏰ 1天
**负责人：** Subagent (deepseek v4)  
**优先级：** 🔴 P0 - 阻塞后续所有任务

**输入文件：**
- `app/src/api/api_server.c` (当前骨架)
- `app/include/rm/api/api_server.h`
- mongoose 文档

**输出：**
- 完整的 `api_server_thread()` 实现
- Mongoose 管理器初始化
- 错误处理（端口占用）
- 10Hz 定时器框架

**详细需求：**

1. **替换占位代码为真实实现**
```c
struct rm_api_server {
    rm_api_server_cfg_t cfg;
    pthread_t thread;
    volatile int running;
    volatile int error;
    char error_msg[128];
    uint64_t start_time_ms;
    
    struct mg_mgr mgr;  // 替换 mgr_placeholder
};
```

2. **实现线程函数**
```c
static void *api_server_thread(void *arg) {
    rm_api_server_t *srv = (rm_api_server_t *)arg;
    
    mg_mgr_init(&srv->mgr);
    
    char addr[64];
    snprintf(addr, sizeof(addr), "0.0.0.0:%u", srv->cfg.port);
    
    struct mg_connection *c = mg_http_listen(&srv->mgr, addr, 
                                             api_event_handler, srv);
    if (c == NULL) {
        snprintf(srv->error_msg, sizeof(srv->error_msg),
                "Failed to bind port %u", srv->cfg.port);
        srv->error = 1;
        rm_log_error("API: %s", srv->error_msg);
        return NULL;
    }
    
    srv->start_time_ms = mg_millis();
    rm_log_info("API: Server listening on %s", addr);
    
    // 10Hz 定时器（将在任务 1.2 实现）
    mg_timer_add(&srv->mgr, 100, MG_TIMER_REPEAT, 
                 ws_telemetry_timer, srv);
    
    while (srv->running) {
        mg_mgr_poll(&srv->mgr, 50);  // 50ms 轮询
    }
    
    mg_mgr_free(&srv->mgr);
    rm_log_info("API: Server stopped");
    return NULL;
}
```

3. **实现 uptime 函数**
```c
uint64_t rm_api_server_uptime_ms(const rm_api_server_t *srv) {
    if (srv == NULL || srv->start_time_ms == 0) {
        return 0;
    }
    return mg_millis() - srv->start_time_ms;
}
```

**验收标准：**
- [ ] 服务器可启动，监听 0.0.0.0:8080
- [ ] 访问 http://localhost:8080 返回响应（即使是 404）
- [ ] 端口占用时正确设置 `error=1` 和错误信息
- [ ] `rm_api_server_stop()` 可优雅停止服务器
- [ ] 无内存泄漏（valgrind 检查）

---

### 任务 1.2: 路由分发器 ⏰ 1天
**负责人：** Subagent (deepseek v4)  
**优先级：** 🔴 P0  
**依赖：** 任务 1.1 完成

**输入文件：**
- `app/src/api/api_server.c` (带任务 1.1 的实现)
- `app/include/rm/api/api_handlers.h`

**输出：**
- 完整的 `api_event_handler()` 实现
- 12 个路由匹配
- PUT/POST 日志记录
- WebSocket 升级处理（占位）

**详细需求：**

1. **事件处理器框架**
```c
static void api_event_handler(struct mg_connection *c, int ev, void *ev_data)
{
    rm_api_server_t *srv = (rm_api_server_t *)c->fn_data;
    
    if (ev == MG_EV_HTTP_MSG) {
        struct mg_http_message *hm = (struct mg_http_message *)ev_data;
        
        // 记录 PUT/POST 请求
        if (mg_vcmp(&hm->method, "PUT") == 0 || 
            mg_vcmp(&hm->method, "POST") == 0) {
            char uri[128] = {0};
            snprintf(uri, sizeof(uri), "%.*s", 
                    (int)hm->uri.len, hm->uri.ptr);
            rm_log_info("API: %.*s %s from %M", 
                       (int)hm->method.len, hm->method.ptr,
                       uri, mg_print_ip, &c->rem);
        }
        
        // 路由分发
        api_route_request(c, hm, srv);
        
    } else if (ev == MG_EV_WS_OPEN) {
        rm_log_info("API: WS client connected from %M", 
                   mg_print_ip, &c->rem);
        // 发送欢迎消息（Phase 3 实现）
        
    } else if (ev == MG_EV_WS_MSG) {
        // WebSocket 消息处理（Phase 3 实现）
        
    } else if (ev == MG_EV_CLOSE) {
        if (c->is_websocket) {
            rm_log_info("API: WS client disconnected");
        }
    }
}
```

2. **路由表实现**
```c
static void api_route_request(struct mg_connection *c,
                             struct mg_http_message *hm,
                             rm_api_server_t *srv)
{
    // GET /api/v1/status/summary
    if (mg_http_match_uri(hm, "/api/v1/status/summary")) {
        if (mg_vcmp(&hm->method, "GET") == 0) {
            rm_api_handle_get_status_summary(c, hm, srv);
            return;
        }
    }
    
    // GET /api/v1/game/state
    if (mg_http_match_uri(hm, "/api/v1/game/state")) {
        if (mg_vcmp(&hm->method, "GET") == 0) {
            rm_api_handle_get_game_state(c, hm, srv);
            return;
        }
    }
    
    // PUT /api/v1/game/work-mode
    if (mg_http_match_uri(hm, "/api/v1/game/work-mode")) {
        if (mg_vcmp(&hm->method, "PUT") == 0) {
            rm_api_handle_put_work_mode(c, hm, srv);
            return;
        }
    }
    
    // PUT /api/v1/game/hp
    if (mg_http_match_uri(hm, "/api/v1/game/hp")) {
        if (mg_vcmp(&hm->method, "PUT") == 0) {
            rm_api_handle_put_hp(c, hm, srv);
            return;
        }
    }
    
    // POST /api/v1/game/damage
    if (mg_http_match_uri(hm, "/api/v1/game/damage")) {
        if (mg_vcmp(&hm->method, "POST") == 0) {
            rm_api_handle_post_damage(c, hm, srv);
            return;
        }
    }
    
    // GET /api/v1/armor/hits/recent
    if (mg_http_match_uri(hm, "/api/v1/armor/hits/recent")) {
        if (mg_vcmp(&hm->method, "GET") == 0) {
            rm_api_handle_get_armor_hits(c, hm, srv);
            return;
        }
    }
    
    // GET /api/v1/modules/status
    if (mg_http_match_uri(hm, "/api/v1/modules/status")) {
        if (mg_vcmp(&hm->method, "GET") == 0) {
            rm_api_handle_get_modules_status(c, hm, srv);
            return;
        }
    }
    
    // PUT /api/v1/shooter/limits
    if (mg_http_match_uri(hm, "/api/v1/shooter/limits")) {
        if (mg_vcmp(&hm->method, "PUT") == 0) {
            rm_api_handle_put_shooter_limits(c, hm, srv);
            return;
        }
    }
    
    // GET /api/v1/config/robot
    // PUT /api/v1/config/robot
    if (mg_http_match_uri(hm, "/api/v1/config/robot")) {
        if (mg_vcmp(&hm->method, "GET") == 0) {
            rm_api_handle_get_config(c, hm, srv);
            return;
        }
        if (mg_vcmp(&hm->method, "PUT") == 0) {
            rm_api_handle_put_config(c, hm, srv);
            return;
        }
    }
    
    // PUT /api/v1/lights/effect
    if (mg_http_match_uri(hm, "/api/v1/lights/effect")) {
        if (mg_vcmp(&hm->method, "PUT") == 0) {
            rm_api_handle_put_lights_effect(c, hm, srv);
            return;
        }
    }
    
    // POST /api/v1/lights/channel
    if (mg_http_match_uri(hm, "/api/v1/lights/channel")) {
        if (mg_vcmp(&hm->method, "POST") == 0) {
            rm_api_handle_post_lights_channel(c, hm, srv);
            return;
        }
    }
    
    // GET /api/v1/docs - OpenAPI 文档
    if (mg_http_match_uri(hm, "/api/v1/docs")) {
        if (mg_vcmp(&hm->method, "GET") == 0) {
            rm_api_handle_get_docs(c, hm, srv);
            return;
        }
    }
    
    // 404 Not Found
    mg_http_reply(c, 404, "Content-Type: application/json\r\n",
                 "{\"error\":\"Not found\"}\n");
}
```

3. **WebSocket 升级处理（占位）**
```c
// 在 api_event_handler 中
if (ev == MG_EV_HTTP_MSG) {
    // 检查是否为 WebSocket 升级请求
    if (mg_http_match_uri(hm, "/ws")) {
        mg_ws_upgrade(c, hm, NULL);
        rm_log_info("API: WS client upgraded from %M", 
                   mg_print_ip, &c->rem);
        return;
    }
    // ... 其他路由
}
```

**验收标准：**
- [ ] 所有 12 个路由返回正确的 HTTP 状态码（200/404）
- [ ] PUT/POST 请求被记录到日志，包含 URI 和客户端 IP
- [ ] 未知路由返回 404 + JSON 错误消息
- [ ] WebSocket 升级请求返回 101 状态码
- [ ] 并发 10 个请求时无崩溃

---

### 任务 1.3: CMakeLists.txt 更新 ⏰ 1小时
**负责人：** 我  
**优先级：** 🔴 P0

**修改内容：**

1. 添加编译选项
```cmake
option(RM_ENABLE_HTTP_API "Build HTTP API server" ON)
```

2. 添加第三方库源文件
```cmake
if(RM_ENABLE_HTTP_API)
    list(APPEND RM_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/mongoose/mongoose.c
        ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/cJSON/cJSON.c
    )
endif()
```

3. 添加 API 源文件
```cmake
if(RM_ENABLE_HTTP_API)
    list(APPEND RM_SOURCES
        src/api/api_mode.c
        src/api/api_server.c
        src/api/api_handlers.c
    )
endif()
```

4. 添加包含路径
```cmake
if(RM_ENABLE_HTTP_API)
    include_directories(
        ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/mongoose
        ${CMAKE_CURRENT_SOURCE_DIR}/../third_party/cJSON
    )
endif()
```

5. 链接 pthread
```cmake
if(RM_ENABLE_HTTP_API)
    target_link_libraries(rm_mc02_v2 pthread)
endif()
```

---

## 时间表

| 任务 | 负责人 | 预计时间 | 状态 |
|------|--------|---------|------|
| 1.1 HTTP 服务器框架 | Subagent | 1 天 | ⏳ 待开始 |
| 1.2 路由分发器 | Subagent | 1 天 | ⏳ 待开始 |
| 1.3 CMake 更新 | 我 | 1 小时 | ⏳ 待开始 |

**总计：** 2-3 天

---

## 里程碑：Phase 1 完成标准

### ✅ 功能验收
- [ ] HTTP 服务器可启动/停止
- [ ] 至少 1 个 REST API 端点返回响应（即使是占位）
- [ ] 日志记录正常
- [ ] 端口占用时正确报错

### ✅ 性能验收
- [ ] 服务器启动时间 < 1 秒
- [ ] 单次请求响应时间 < 50ms
- [ ] 并发 10 个请求无崩溃
- [ ] 24 小时运行无内存泄漏

### ✅ 代码质量
- [ ] 编译无警告
- [ ] 通过 cppcheck 静态检查
- [ ] 函数注释完整

---

## 风险与缓解

### 风险 1: Mongoose 版本兼容性
**概率：** 中  
**影响：** 中  
**缓解：** 使用稳定版本（v7.14），参考官方示例

### 风险 2: 线程安全问题
**概率：** 高  
**影响：** 高  
**缓解：** 
- 所有对 game_state 等模块的访问已有锁
- mg_mgr 仅在单个线程中访问

### 风险 3: 端口冲突
**概率：** 低  
**影响：** 中  
**缓解：** 
- 错误处理已实现
- OLED 显示错误信息

---

## 下一步

Phase 1 完成后，立即进入 **Phase 2 并行开发阶段**：
- Subagent A: 状态查询 API
- Subagent B: 游戏控制 API
- Subagent C: 配置灯效 API
- Subagent D: LOGO 生成

预计 3-4 天完成所有 REST API 端点。
