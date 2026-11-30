/* 0041b208 ui_page_armor_id_setup_cb (was FUN_0041b208) */
#define k_module_fault_mask 0x7fe
#define k_module_errno_absent 0x52
#define k_armor_id_broadcast 0xff
#define k_cmd_armor_id_set 0x1005
#define k_ui_event_short_enter 4
void ui_page_armor_id_setup_cb(int page) __asm__("FUN_0041b208");
void ui_page_armor_id_setup_cb(int page) /* page: armor id setup page */

{
  int tmp_i; /* event/errno result */
  byte armor_id; /* armor id value */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  undefined1 fault_buf [12]; /* fault status buffer */
  unsigned char __pad16[16]; unsigned char __frame[2062];
#define fault_mask (*( uint * )( __frame + 0 )) /* module fault mask */
#define payload (*( byte (*)[12] )( __frame + 4 )) /* armor id payload */

  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  payload[0] = *(byte *)(page + 4);
  module_state_errno_fault_get(fault_buf);
  if ((((((fault_mask & k_module_fault_mask) != 0) && (tmp_i = module_state_errno_get(1), tmp_i != k_module_errno_absent)) &&
       (tmp_i = module_state_errno_get(2), tmp_i != k_module_errno_absent)) &&
      ((((tmp_i = module_state_errno_get(3), tmp_i != k_module_errno_absent &&
         (tmp_i = module_state_errno_get(4), tmp_i != k_module_errno_absent)) &&
        ((tmp_i = module_state_errno_get(5), tmp_i != k_module_errno_absent &&
         ((tmp_i = module_state_errno_get(6), tmp_i != k_module_errno_absent &&
          (tmp_i = module_state_errno_get(7), tmp_i != k_module_errno_absent)))))) &&
       (tmp_i = module_state_errno_get(8), tmp_i != k_module_errno_absent)))) &&
     (((tmp_i = module_state_errno_get(9), tmp_i != k_module_errno_absent &&
       (tmp_i = module_state_errno_get(10), tmp_i != k_module_errno_absent)) && (payload[0] == 1)))) {
    UiTips(page,TIPS_SETTING_ARMOR_CONFLICT,2000,1);
    goto LAB_0041b3ec;
  }
  if (payload[0] == 1) {
    armor_id = k_armor_id_broadcast;
LAB_0041b344:
    payload[0] = armor_id;
  }
  else {
    armor_id = payload[0] - 2;
    if (1 < payload[0]) goto LAB_0041b344;
  }
  protocol_sendcfg_receiver(cfg_buf,2,7,0x1f);
  protocol_sendcfg_attr(cfg_buf,1,0,0,0);
  protocol_sendcfg_version(cfg_buf,1);
  protocol_send(cfg_buf,k_cmd_armor_id_set,payload,1);
  if (payload[0] == k_armor_id_broadcast) {
    UiTipsPic(page,TIPS_SETTING_ARMOR_ID_SUCCESS,&k_ui_tips_armor_id_success_pic,5000,1);
  }
  else {
    UiTips(page,TIPS_SETTING_ARMOR_ID_SUCCESS,2000,1);
  }
  armon_set_autoid_state(5);
LAB_0041b3ec:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}


