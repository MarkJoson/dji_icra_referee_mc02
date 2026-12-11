/*
 * RM MC02 v2 - declarative page stack, generic pages and remote GUI.
 *
 * The page tree mirrors the golden UiPageRegister()/UiPageEnterPageLine()
 * model: every page owns up to 12 named child lines; the selected line is
 * 1-based (0 when there are no children); a short ENTER opens the child
 * registered for that line and a long ENTER opens the long-press child.
 * ESC returns to the parent page, long ESC returns to the root page and a
 * 2999-tick key idle timeout resumes the main page.
 *
 * Remote GUI commands (golden gui_current_page_req_handle /
 * gui_set_page_handle):
 *   0x1410 request  -> 0x1411 reply: 20-byte page name, 20 bytes per child
 *                      (up to 20 children), selected line, child count.
 *   0x1412 request  -> 0x1413 reply: 4-byte big-endian enter result.
 */
#include "rm/app/hmi.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rm/core/endian.h"

#define NAV_STACK_MAX 24u
#define NAV_QUERY_SIZE 0x1a6u
#define NAV_PAGE_NAME_LEN 0x13u
#define NAV_PAGE_NAME_STRIDE 0x14u
#define NAV_QUERY_SELECTED_OFF 0x1a4u
#define NAV_QUERY_COUNT_OFF 0x1a5u

struct rm_ui_nav {
    char status[24];
    rm_canvas_t *canvas;
    rm_ui_i18n_t *i18n;
    rm_ui_page_t *root;
    rm_ui_page_t *current;
    rm_ui_page_t *stack[NAV_STACK_MAX];
    unsigned depth;
    uint32_t idle_ticks;
    int last_enter_result;
    rm_ui_page_t *pages[96];
    unsigned page_count;
};

/* ------------------------------------------------------------------ */
/* Tree helpers                                                        */
/* ------------------------------------------------------------------ */

static rm_ui_page_t *nav_find_by_name(rm_ui_nav_t *nav, const char *name)
{
    unsigned i;

    if (nav == NULL || name == NULL || name[0] == '\0') {
        return NULL;
    }
    for (i = 0u; i < nav->page_count; i++) {
        if (strcmp(nav->pages[i]->name, name) == 0) {
            return nav->pages[i];
        }
    }
    return NULL;
}

rm_ui_page_t *rm_ui_nav_find(rm_ui_nav_t *nav, const char *name)
{
    return nav_find_by_name(nav, name);
}

static void nav_reset_selection(rm_ui_page_t *page)
{
    page->selected = page->child_count != 0u ? 1u : 0u;
}

/* Golden UiPageSetCurrent(): parent link, selection reset, refresh+redraw. */
static void nav_set_current_internal(rm_ui_nav_t *nav, rm_ui_page_t *page)
{
    int entered;

    if (nav == NULL || page == NULL) {
        return;
    }
    entered = nav->current != page;
    if (nav->current != NULL && nav->current != page) {
        page->parent = nav->current;
    }
    nav->current = page;
    nav_reset_selection(page);
    /*
     * Only an actual page entry sets the golden refresh+refresh-request
     * bits (0x11).  Redrawing the current page must not look like a new
     * navigation: pages such as the Ext-Mon inquiry consume bit 0x10 to
     * issue a fresh 0x39A0 query, and a same-page redraw would otherwise
     * re-query and clear the just-received reply table.
     */
    if (entered) {
        page->flags = (uint8_t)(page->flags | 0x11u);
    }
}

/* ------------------------------------------------------------------ */
/* Lifecycle                                                           */
/* ------------------------------------------------------------------ */

rm_ui_nav_t *rm_ui_nav_create(rm_canvas_t *canvas, rm_ui_i18n_t *i18n)
{
    rm_ui_nav_t *nav = (rm_ui_nav_t *)calloc(1u, sizeof(*nav));

    if (nav == NULL) {
        return NULL;
    }
    nav->canvas = canvas;
    nav->i18n = i18n;
    return nav;
}

void rm_ui_nav_destroy(rm_ui_nav_t *nav)
{
    free(nav);
}

rm_err_t rm_ui_nav_register(rm_ui_nav_t *nav, rm_ui_page_t *page,
                            const char *parent_name, const char *line_name,
                            int long_press)
{
    rm_ui_page_t *parent;
    unsigned i;

    if (nav == NULL || page == NULL || page->name[0] == '\0') {
        return RM_ERR_PARAM;
    }
    parent = nav_find_by_name(nav, page->name);
    if (parent != NULL && parent != page) {
        return RM_ERR_EXIST;
    }
    if (nav->page_count >= RM_ARRAY_SIZE(nav->pages)) {
        return RM_ERR_NOSPC;
    }
    if (nav->root == NULL) {
        nav->root = page;
        nav->current = page;
        page->nav = nav;
        nav->pages[nav->page_count++] = page;
        nav_reset_selection(page);
        return RM_OK;
    }
    if (parent_name == NULL || line_name == NULL) {
        return RM_ERR_PARAM;
    }
    parent = nav_find_by_name(nav, parent_name);
    if (parent == NULL) {
        return RM_ERR_NOENT;
    }
    if (parent->child_count >= RM_UI_PAGE_MAX_CHILDREN) {
        return RM_ERR_NOSPC;
    }
    /*
     * Golden naming trap (verified at 0x4159fc): the `long_press`
     * argument selects the table, but table +0x94 (long_press == 0) is
     * read by CommonLongPressEnter and table +0x114 (long_press != 0) by
     * CommonShortPressEnter.  The clean-room names follow the consumer:
     *   long_press != 0 -> child_short (short ENTER)
     *   long_press == 0 -> child_long_pages (long ENTER)
     */
    for (i = 0u; i < parent->child_count; i++) {
        if (strncmp(parent->child_lines[i], line_name,
                    RM_UI_PAGE_LINE_NAME_MAX) == 0) {
            if (long_press) {
                parent->child_short[i] = page;
            } else {
                parent->child_long_pages[i] = page;
            }
            parent->child_long[i] = (uint8_t)(long_press != 0);
            page->nav = nav;
            nav->pages[nav->page_count++] = page;
            return RM_OK;
        }
    }
    (void)snprintf(parent->child_lines[parent->child_count],
                   RM_UI_PAGE_LINE_NAME_MAX, "%s", line_name);
    parent->child_long[parent->child_count] = (uint8_t)(long_press != 0);
    if (long_press) {
        parent->child_short[parent->child_count] = page;
    } else {
        parent->child_long_pages[parent->child_count] = page;
    }
    parent->child_count++;
    parent->line_count = parent->child_count;
    if (parent->selected == 0u) {
        parent->selected = 1u;
    }
    page->nav = nav;
    nav->pages[nav->page_count++] = page;
    return RM_OK;
}

rm_err_t rm_ui_nav_unregister(rm_ui_nav_t *nav, const char *parent_name,
                              const char *line_name)
{
    rm_ui_page_t *parent;
    unsigned i;
    unsigned j;

    if (nav == NULL || parent_name == NULL || line_name == NULL) {
        return RM_ERR_PARAM;
    }
    parent = nav_find_by_name(nav, parent_name);
    if (parent == NULL) {
        return RM_ERR_NOENT;
    }
    for (i = 0u; i < parent->child_count; i++) {
        if (strncmp(parent->child_lines[i], line_name,
                    RM_UI_PAGE_LINE_NAME_MAX) != 0) {
            continue;
        }
        for (j = i; j + 1u < parent->child_count; j++) {
            memcpy(parent->child_lines[j], parent->child_lines[j + 1u],
                   RM_UI_PAGE_LINE_NAME_MAX);
            parent->child_short[j] = parent->child_short[j + 1u];
            parent->child_long_pages[j] = parent->child_long_pages[j + 1u];
            parent->child_long[j] = parent->child_long[j + 1u];
        }
        parent->child_count--;
        parent->child_short[parent->child_count] = NULL;
        parent->child_long_pages[parent->child_count] = NULL;
        parent->child_lines[parent->child_count][0] = '\0';
        parent->line_count = parent->child_count;
        if (parent->selected > parent->child_count) {
            parent->selected = parent->child_count;
        }
        return RM_OK;
    }
    return RM_ERR_NOENT;
}

/* ------------------------------------------------------------------ */
/* Navigation                                                          */
/* ------------------------------------------------------------------ */

rm_err_t rm_ui_nav_push(rm_ui_nav_t *nav, rm_ui_page_t *page)
{
    if (nav == NULL || page == NULL) {
        return RM_ERR_PARAM;
    }
    if (nav->depth < NAV_STACK_MAX && nav->current != NULL) {
        nav->stack[nav->depth++] = nav->current;
    }
    nav_set_current_internal(nav, page);
    return RM_OK;
}

rm_err_t rm_ui_nav_pop(rm_ui_nav_t *nav)
{
    rm_ui_page_t *page;

    if (nav == NULL) {
        return RM_ERR_PARAM;
    }
    if (nav->depth != 0u) {
        page = nav->stack[--nav->depth];
        nav->current = page;
        page->flags = (uint8_t)(page->flags | 0x11u);
        return RM_OK;
    }
    if (nav->current != NULL && nav->current->parent != NULL) {
        nav->current = nav->current->parent;
        nav->current->flags = (uint8_t)(nav->current->flags | 0x11u);
        return RM_OK;
    }
    return RM_ERR_NOENT;
}

rm_err_t rm_ui_nav_set_current(rm_ui_nav_t *nav, rm_ui_page_t *page)
{
    if (nav == NULL || page == NULL) {
        return RM_ERR_PARAM;
    }
    nav_set_current_internal(nav, page);
    return RM_OK;
}

rm_err_t rm_ui_nav_resume_main(rm_ui_nav_t *nav)
{
    if (nav == NULL || nav->root == NULL) {
        return RM_ERR_STATE;
    }
    nav->depth = 0u;
    nav->current = nav->root;
    nav->root->flags = (uint8_t)(nav->root->flags | 0x11u);
    return RM_OK;
}

rm_ui_page_t *rm_ui_nav_current(const rm_ui_nav_t *nav)
{
    return nav == NULL ? NULL : nav->current;
}

rm_ui_page_t *rm_ui_nav_main(const rm_ui_nav_t *nav)
{
    return nav == NULL ? NULL : nav->root;
}

int rm_ui_nav_depth(const rm_ui_nav_t *nav)
{
    return nav == NULL ? 0 : (int)nav->depth;
}

int rm_ui_nav_is_first(const rm_ui_nav_t *nav)
{
    return nav != NULL && nav->current == nav->root;
}

int rm_ui_nav_enter_page_line(rm_ui_nav_t *nav, const char *page_name,
                              uint8_t line_index, uint8_t enter_kind)
{
    rm_ui_page_t *page;
    rm_ui_page_t *target;
    rm_ui_key_fn fn;
    int lng;

    if (nav == NULL) {
        return -1;
    }
    if (enter_kind > 1u) {
        return -3;
    }
    /*
     * Golden UiPageEnterPageLine(): kind 1 invokes the short-enter
     * callback (+0x19c), kind 0 the long-enter callback (+0x198).
     */
    lng = enter_kind == 0u;
    if (page_name == NULL || strcmp(page_name, "None") == 0) {
        page = nav->current;
    } else {
        (void)rm_ui_nav_resume_main(nav);
        page = nav_find_by_name(nav, page_name);
        if (page == NULL) {
            return -1;
        }
        nav_set_current_internal(nav, page);
    }
    if (page == NULL) {
        return -1;
    }
    {
        unsigned max_line = page->line_count > page->child_count
                                ? page->line_count
                                : page->child_count;

        /*
         * Dynamically populated pages (scan list, error list, game option
         * lists) have no items until their first draw; accept the full
         * generic-list range so UiPageEnterPageLine can select a line
         * before that refresh.
         */
        if (max_line == 0u && page->ops != NULL &&
            (page->ops->short_enter != NULL ||
             page->ops->long_enter != NULL)) {
            max_line = RM_UI_LIST_MAX_ITEMS;
        }
        if ((unsigned)line_index > max_line + 1u) {
            return -2;
        }
    }
    page->selected = line_index;
    page->flags = (uint8_t)(page->flags | 1u);
    if (lng) {
        target = (page->selected >= 1u &&
                  page->selected <= page->child_count)
                     ? page->child_long_pages[page->selected - 1u]
                     : NULL;
        fn = page->ops != NULL ? page->ops->long_enter : NULL;
    } else {
        target = (page->selected >= 1u &&
                  page->selected <= page->child_count)
                     ? page->child_short[page->selected - 1u]
                     : NULL;
        fn = page->ops != NULL ? page->ops->short_enter : NULL;
    }
    if (target != NULL) {
        nav_set_current_internal(nav, target);
        return 0;
    }
    if (fn != NULL) {
        fn(page, lng ? RM_UI_ACT_LONG_ENTER : RM_UI_ACT_SHORT_ENTER,
           page->user);
        return 0;
    }
    return -3;
}

void rm_ui_page_set_event(rm_ui_page_t *page, uint8_t bits)
{
    if (page != NULL) {
        page->flags = (uint8_t)(page->flags | bits);
    }
}

void rm_ui_page_clean_event(rm_ui_page_t *page, uint8_t bits)
{
    if (page != NULL) {
        page->flags = (uint8_t)(page->flags & (uint8_t)~bits);
    }
}

uint8_t rm_ui_page_get_event(rm_ui_page_t *page, uint8_t mask)
{
    return page == NULL ? 0u : (uint8_t)(page->flags & mask);
}

/* ------------------------------------------------------------------ */
/* Key handling                                                        */
/* ------------------------------------------------------------------ */

static void nav_call(rm_ui_page_t *page, rm_ui_action_t action)
{
    rm_ui_key_fn fn = NULL;

    if (page == NULL || page->ops == NULL) {
        return;
    }
    switch (action) {
    case RM_UI_ACT_SHORT_ENTER:
        fn = page->ops->short_enter;
        break;
    case RM_UI_ACT_SHORT_ESC:
        fn = page->ops->short_esc;
        break;
    case RM_UI_ACT_SHORT_UP:
        fn = page->ops->short_up;
        break;
    case RM_UI_ACT_SHORT_DOWN:
        fn = page->ops->short_down;
        break;
    case RM_UI_ACT_LONG_ENTER:
        fn = page->ops->long_enter;
        break;
    case RM_UI_ACT_LONG_ESC:
        fn = page->ops->long_esc;
        break;
    case RM_UI_ACT_LONG_UP:
        fn = page->ops->long_up;
        break;
    case RM_UI_ACT_LONG_DOWN:
        fn = page->ops->long_down;
        break;
    }
    if (fn != NULL) {
        fn(page, action, page->user);
    }
}

static void nav_default_move(rm_ui_page_t *page, int delta)
{
    int selected;

    if (page == NULL || page->child_count == 0u) {
        return;
    }
    selected = (int)page->selected;
    if (selected < 1) {
        selected = 1;
    }
    selected += delta;
    if (selected < 1) {
        selected = (int)page->child_count;
    }
    if (selected > (int)page->child_count) {
        selected = 1;
    }
    page->selected = (uint8_t)selected;
    page->flags = (uint8_t)(page->flags | 1u);
}

static void nav_default_enter(rm_ui_nav_t *nav, rm_ui_page_t *page, int lng)
{
    rm_ui_page_t *target = NULL;

    if (page == NULL) {
        return;
    }
    if (page->selected >= 1u && page->selected <= page->child_count) {
        target = lng ? page->child_long_pages[page->selected - 1u]
                     : page->child_short[page->selected - 1u];
    }
    if (target != NULL) {
        nav_set_current_internal(nav, target);
    } else {
        page->flags =
            (uint8_t)(page->flags | (uint8_t)(lng ? 0x08u : 0x04u));
    }
}

int rm_ui_nav_key(rm_ui_nav_t *nav, uint32_t key_bits)
{
    rm_ui_page_t *page;
    int handled = 0;

    if (nav == NULL || nav->current == NULL || key_bits == 0u) {
        return 0;
    }
    page = nav->current;
    if ((key_bits & RM_UI_KEY_ENTER) != 0u) {
        if (page->ops != NULL && page->ops->short_enter != NULL) {
            nav_call(page, RM_UI_ACT_SHORT_ENTER);
        } else {
            nav_default_enter(nav, page, 0);
        }
        handled = 1;
    }
    if ((key_bits & RM_UI_KEY_ESC) != 0u) {
        if (page->ops != NULL && page->ops->short_esc != NULL) {
            nav_call(page, RM_UI_ACT_SHORT_ESC);
        } else if (nav->depth != 0u) {
            (void)rm_ui_nav_pop(nav);
        } else if (page->parent != NULL) {
            nav->current = page->parent;
            nav->current->flags = (uint8_t)(nav->current->flags | 0x11u);
        }
        handled = 1;
    }
    if ((key_bits & RM_UI_KEY_UP) != 0u) {
        if (page->ops != NULL && page->ops->short_up != NULL) {
            nav_call(page, RM_UI_ACT_SHORT_UP);
        } else {
            nav_default_move(page, -1);
        }
        handled = 1;
    }
    if ((key_bits & RM_UI_KEY_DOWN) != 0u) {
        if (page->ops != NULL && page->ops->short_down != NULL) {
            nav_call(page, RM_UI_ACT_SHORT_DOWN);
        } else {
            nav_default_move(page, 1);
        }
        handled = 1;
    }
    if ((key_bits & RM_UI_KEY_ENTER_LONG) != 0u) {
        if (page->ops != NULL && page->ops->long_enter != NULL) {
            nav_call(page, RM_UI_ACT_LONG_ENTER);
        } else {
            nav_default_enter(nav, page, 1);
        }
        handled = 1;
    }
    if ((key_bits & RM_UI_KEY_ESC_LONG) != 0u) {
        if (page->ops != NULL && page->ops->long_esc != NULL) {
            nav_call(page, RM_UI_ACT_LONG_ESC);
        } else {
            (void)rm_ui_nav_resume_main(nav);
        }
        handled = 1;
    }
    if ((key_bits & RM_UI_KEY_UP_LONG) != 0u) {
        if (page->ops != NULL && page->ops->long_up != NULL) {
            nav_call(page, RM_UI_ACT_LONG_UP);
        } else {
            nav_default_move(page, -1);
        }
        handled = 1;
    }
    if ((key_bits & RM_UI_KEY_DOWN_LONG) != 0u) {
        if (page->ops != NULL && page->ops->long_down != NULL) {
            nav_call(page, RM_UI_ACT_LONG_DOWN);
        } else {
            nav_default_move(page, 1);
        }
        handled = 1;
    }
    if (handled) {
        nav->idle_ticks = 0u;
    }
    return handled;
}

int rm_ui_nav_idle_tick(rm_ui_nav_t *nav)
{
    if (nav == NULL) {
        return 0;
    }
    nav->idle_ticks++;
    if (nav->idle_ticks > RM_UI_KEY_IDLE_TIMEOUT_TICKS) {
        nav->idle_ticks = 0u;
        if (!rm_ui_nav_is_first(nav)) {
            (void)rm_ui_nav_resume_main(nav);
            return 1;
        }
    }
    return 0;
}

void rm_ui_nav_key_timeout_reset(rm_ui_nav_t *nav)
{
    if (nav != NULL) {
        nav->idle_ticks = 0u;
    }
}

/* ------------------------------------------------------------------ */
/* Refresh                                                             */
/* ------------------------------------------------------------------ */

void rm_ui_nav_set_status(rm_ui_nav_t *nav, const char *text)
{
    (void)snprintf(nav->status, sizeof(nav->status), "%s", text);
}

void rm_ui_nav_refresh(rm_ui_nav_t *nav)
{
    rm_ui_page_t *page;

    if (nav == NULL || nav->canvas == NULL) {
        return;
    }
    page = nav->current;
    if (page == NULL || page->ops == NULL || page->ops->draw == NULL) {
        return;
    }
    page->ops->draw(page, nav->canvas, page->user);
    (void)rm_canvas_flush(nav->canvas);
}

/* ------------------------------------------------------------------ */
/* Remote GUI                                                          */
/* ------------------------------------------------------------------ */

static void nav_reply_v0(rm_ui_nav_t *nav, rm_proto_engine_t *engine,
                         const uint8_t *frame, uint16_t cmd,
                         const void *payload, size_t len)
{
    rm_proto_sendcfg_t cfg;

    RM_UNUSED(nav);
    if (engine == NULL || frame == NULL) {
        return;
    }
    rm_proto_sendcfg_init(&cfg);
    cfg.receiver_robot_type = frame[8];
    cfg.receiver_module_type = (uint8_t)(frame[9] >> 5);
    cfg.receiver_module_attr = (uint8_t)(frame[9] & 0x1fu);
    (void)rm_proto_send_v0(engine, &cfg, cmd, payload, len);
}

int rm_ui_nav_current_page_req(rm_ui_nav_t *nav, rm_proto_engine_t *engine,
                               const uint8_t *frame, size_t len)
{
    uint8_t reply[NAV_QUERY_SIZE];
    rm_ui_page_t *page;
    unsigned i;

    if (nav == NULL || frame == NULL || len < 0x0fu) {
        return 0;
    }
    page = nav->current;
    if (page == NULL) {
        return 0;
    }
    memset(reply, 0, sizeof(reply));
    (void)snprintf((char *)reply, NAV_PAGE_NAME_LEN + 1u, "%.*s",
                   (int)NAV_PAGE_NAME_LEN, page->name);
    for (i = 0u; i < page->child_count && i < 20u; i++) {
        (void)snprintf((char *)reply + NAV_PAGE_NAME_STRIDE * (i + 1u),
                       NAV_PAGE_NAME_LEN + 1u, "%.*s",
                       (int)NAV_PAGE_NAME_LEN, page->child_lines[i]);
    }
    reply[NAV_QUERY_SELECTED_OFF] = page->selected;
    reply[NAV_QUERY_COUNT_OFF] = page->child_count;
    nav_reply_v0(nav, engine, frame, RM_CMD_UI_PAGE_QUERY_REPLY, reply, sizeof(reply));
    return 1;
}

int rm_ui_nav_last_enter_result(const rm_ui_nav_t *nav)
{
    return nav == NULL ? -1 : nav->last_enter_result;
}

int rm_ui_nav_set_page_req(rm_ui_nav_t *nav, rm_proto_engine_t *engine,
                           const uint8_t *frame, size_t len)
{
    char page_name[NAV_PAGE_NAME_LEN + 1u];
    uint32_t rc;
    uint8_t reply[4];
    uint8_t line_index;
    uint8_t enter_kind;
    int result;

    if (nav == NULL || frame == NULL || len < 0x0fu + NAV_PAGE_NAME_STRIDE +
                                               2u) {
        return 0;
    }
    memcpy(page_name, frame + 0x0fu, NAV_PAGE_NAME_LEN);
    page_name[NAV_PAGE_NAME_LEN] = '\0';
    line_index = frame[0x0fu + NAV_PAGE_NAME_STRIDE];
    enter_kind = frame[0x0fu + NAV_PAGE_NAME_STRIDE + 1u];
    result = rm_ui_nav_enter_page_line(nav, page_name, line_index,
                                       enter_kind);
    nav->last_enter_result = result;
    if (result == 0) {
        rm_ui_nav_key_timeout_reset(nav);
    }
    rc = (uint32_t)result;
    rm_put_be32(reply, rc);
    nav_reply_v0(nav, engine, frame, RM_CMD_UI_PAGE_ENTER_REPLY, reply, sizeof(reply));
    return 1;
}

/* ------------------------------------------------------------------ */
/* Generic list page                                                   */
/* ------------------------------------------------------------------ */

static const char *list_value_text(const rm_ui_list_item_t *item,
                                   char *buf, size_t cap)
{
    if (item->kind == RM_UI_ITEM_CHECKBOX) {
        (void)snprintf(buf, cap, "[%c]", item->checked ? 'x' : ' ');
    } else if (item->kind == RM_UI_ITEM_NUMBER) {
        (void)snprintf(buf, cap, "%d", (int)item->value);
    } else {
        (void)snprintf(buf, cap, "%s", "");
    }
    return buf;
}

void rm_ui_list_draw(rm_ui_page_t *page, rm_canvas_t *canvas, void *user)
{
    rm_ui_list_page_t *list = (rm_ui_list_page_t *)user;
    unsigned visible;
    unsigned top;
    unsigned row;
    int heading = 0;
    char value[16];

    if (page == NULL || canvas == NULL || list == NULL) {
        return;
    }
    rm_canvas_clear(canvas, 0);
    if (page->nav != NULL && page->nav->status[0] != '\0') {
        (void)rm_canvas_text(canvas, 0, 0, page->nav->status, RM_UI_FONT_6X8, 0);
        heading = 8;
    }
    (void)rm_canvas_text(canvas, 0, heading, page->name, RM_UI_FONT_6X12, 0);
    rm_canvas_hline(canvas, 0, RM_UI_WIDTH - 1, 12 + heading, 1);
    visible = list->visible != 0u ? list->visible : 5u;
    if (visible > (heading ? 4u : 5u)) {
        visible = heading ? 4u : 5u;
    }
    if (list->count <= visible) {
        top = 0u;
    } else if (page->selected > 0u &&
               (unsigned)(page->selected - 1u) >= visible) {
        top = (unsigned)(page->selected - 1u) - visible + 1u;
        if (top + visible > list->count) {
            top = list->count - visible;
        }
    } else {
        top = 0u;
    }
    list->top = (uint8_t)top;
    for (row = 0u; row < visible && top + row < list->count; row++) {
        unsigned index = top + row;
        int y = heading + 14 + (int)row * 10;
        int inverted = page->selected > 0u &&
                       (unsigned)(page->selected - 1u) == index;

        if (inverted) {
            rm_canvas_fill_rect(canvas, 0, y - 1, RM_UI_WIDTH - 1, y + 8, 1);
        }
        (void)rm_canvas_text_box(canvas, 2, y, list->items[index].label,
                                 RM_UI_FONT_6X8, inverted, 0, y - 1,
                                 RM_UI_WIDTH - 1, y + 8);
        (void)list_value_text(&list->items[index], value, sizeof(value));
        if (value[0] != '\0') {
            (void)rm_canvas_text_box(canvas, 100, y, value,
                                     RM_UI_FONT_6X8, inverted, 0, y - 1,
                                     RM_UI_WIDTH - 1, y + 8);
        }
    }
    page->flags = (uint8_t)(page->flags & (uint8_t)~3u);
}

void rm_ui_list_action(rm_ui_page_t *page, rm_ui_action_t action, void *user)
{
    rm_ui_list_page_t *list = (rm_ui_list_page_t *)user;
    rm_ui_list_item_t *item;

    if (page == NULL || list == NULL || list->count == 0u) {
        return;
    }
    if (action == RM_UI_ACT_SHORT_UP || action == RM_UI_ACT_LONG_UP) {
        if (page->selected <= 1u) {
            page->selected = list->count;
        } else {
            page->selected--;
        }
        page->flags = (uint8_t)(page->flags | 1u);
        return;
    }
    if (action == RM_UI_ACT_SHORT_DOWN || action == RM_UI_ACT_LONG_DOWN) {
        if (page->selected >= list->count) {
            page->selected = 1u;
        } else {
            page->selected++;
        }
        page->flags = (uint8_t)(page->flags | 1u);
        return;
    }
    if (action == RM_UI_ACT_SHORT_ESC || action == RM_UI_ACT_LONG_ESC) {
        if (action == RM_UI_ACT_LONG_ESC) {
            if (page->nav != NULL) {
                (void)rm_ui_nav_resume_main(page->nav);
            }
        } else if (page->parent != NULL) {
            page->nav->current = page->parent;
            page->parent->flags = (uint8_t)(page->parent->flags | 0x11u);
        }
        return;
    }
    if (page->selected < 1u || page->selected > list->count) {
        return;
    }
    item = &list->items[page->selected - 1u];
    if (item->kind == RM_UI_ITEM_TEXT) {
        rm_ui_page_t *target =
            action == RM_UI_ACT_LONG_ENTER
                ? (page->selected <= page->child_count
                       ? page->child_long_pages[page->selected - 1u]
                       : NULL)
                : (page->selected <= page->child_count
                       ? page->child_short[page->selected - 1u]
                       : NULL);

        if (target != NULL && page->nav != NULL) {
            (void)rm_ui_nav_set_current(page->nav, target);
        }
        return;
    }
    if (item->kind == RM_UI_ITEM_CHECKBOX) {
        item->checked = (uint8_t)(item->checked == 0u ? 1u : 0u);
    } else if (item->kind == RM_UI_ITEM_NUMBER) {
        int32_t value = item->value;
        int32_t step = item->step != 0 ? item->step : 1;

        if (action == RM_UI_ACT_LONG_ENTER) {
            step = -step;
        }
        value += step;
        if (value > item->max_value) {
            value = item->min_value;
        }
        if (value < item->min_value) {
            value = item->max_value;
        }
        item->value = value;
    } else {
        return;
    }
    page->flags = (uint8_t)(page->flags | 1u);
    if (list->on_change != NULL) {
        list->on_change(page, action, list->user);
    }
}

rm_err_t rm_ui_list_init(rm_ui_list_page_t *list, const char *name,
                         rm_ui_nav_t *nav)
{
    static const rm_ui_page_ops_t k_list_ops = {
        rm_ui_list_draw, rm_ui_list_action, rm_ui_list_action,
        rm_ui_list_action, rm_ui_list_action, rm_ui_list_action,
        rm_ui_list_action, rm_ui_list_action, rm_ui_list_action
    };

    if (list == NULL || name == NULL) {
        return RM_ERR_PARAM;
    }
    memset(list, 0, sizeof(*list));
    (void)snprintf(list->page.name, sizeof(list->page.name), "%s", name);
    list->page.nav = nav;
    list->page.ops = &k_list_ops;
    list->page.user = list;
    list->page.selected = 0u;
    list->visible = 5u;
    return RM_OK;
}

rm_err_t rm_ui_list_add(rm_ui_list_page_t *list, const char *label,
                        rm_ui_item_kind_t kind, int32_t value, int32_t min,
                        int32_t max, int32_t step)
{
    rm_ui_list_item_t *item;

    if (list == NULL || label == NULL ||
        list->count >= RM_UI_LIST_MAX_ITEMS) {
        return RM_ERR_NOSPC;
    }
    item = &list->items[list->count];
    (void)snprintf(item->label, sizeof(item->label), "%s", label);
    item->kind = kind;
    item->value = value;
    item->min_value = min;
    item->max_value = max;
    item->step = step;
    item->checked = kind == RM_UI_ITEM_CHECKBOX && value != 0 ? 1u : 0u;
    list->count++;
    list->page.line_count = list->count;
    if (list->page.selected == 0u) {
        list->page.selected = 1u;
    }
    return RM_OK;
}

/* ------------------------------------------------------------------ */
/* Generic information page                                            */
/* ------------------------------------------------------------------ */

static const rm_ui_page_ops_t k_info_ops = {
    rm_ui_info_draw, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

rm_err_t rm_ui_info_init(rm_ui_info_page_t *info, const char *name,
                         rm_ui_nav_t *nav)
{
    if (info == NULL || name == NULL) {
        return RM_ERR_PARAM;
    }
    memset(info, 0, sizeof(*info));
    (void)snprintf(info->page.name, sizeof(info->page.name), "%s", name);
    info->page.nav = nav;
    info->page.ops = &k_info_ops;
    info->page.user = info;
    return RM_OK;
}

void rm_ui_info_draw(rm_ui_page_t *page, rm_canvas_t *canvas, void *user)
{
    rm_ui_info_page_t *info = (rm_ui_info_page_t *)user;
    unsigned i;
    int heading = 0;

    if (page == NULL || canvas == NULL || info == NULL) {
        return;
    }
    rm_canvas_clear(canvas, 0);
    if (page->nav != NULL && page->nav->status[0] != '\0') {
        (void)rm_canvas_text(canvas, 0, 0, page->nav->status, RM_UI_FONT_6X8, 0);
        heading = 8;
    }
    (void)rm_canvas_text(canvas, 0, heading, page->name, RM_UI_FONT_6X12, 0);
    rm_canvas_hline(canvas, 0, RM_UI_WIDTH - 1, 12 + heading, 1);
    for (i = 0u; i < info->count && i < (heading ? 4u : 5u); i++) {
        (void)rm_canvas_gb_text(canvas, 2, heading + 14 + (int)i * 10,
                                info->lines[i], 0);
    }
    page->flags = (uint8_t)(page->flags & (uint8_t)~3u);
}
