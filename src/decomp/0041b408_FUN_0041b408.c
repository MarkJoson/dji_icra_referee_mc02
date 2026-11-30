/* 0041b408 ui_page_module_setup_cb (was FUN_0041b408) */
#define k_module_fault_mask 0x7fe
#define k_module_errno_absent 0x52
#define k_cmd_armor_id_set 0x1005
#define k_cmd_imu_calib_start 0x1203
#define k_cmd_imu_calib_cancel 0x1206
#define k_imu_calib_attr_interval_ms 500
#define k_ui_event_short_enter 4
void ui_page_module_setup_cb(int page) __asm__("FUN_0041b408");
void ui_page_module_setup_cb(int page) /* page: module setup page */

{
  char sel_index; /* selected line index */
  int tmp_i; /* event/errno result */
  undefined1 *tip_text; /* tip text */
  undefined4 duration_ms; /* tip duration */
  undefined4 wait_key; /* wait-for-key flag */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  undefined1 fault_buf [12]; /* fault status buffer */
  unsigned char __pad16[16]; unsigned char __frame[4631];
#define fault_mask (*( uint * )( __frame + 0 )) /* module fault mask */
#define payload_byte (*( undefined1 * )( __frame + 4 )) /* single-byte payload */
#define payload (*( undefined1 (*)[11] )( __frame + 5 )) /* payload byte array */

  payload_byte = 0;
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  sel_index = *(char *)(page + 4);
  if (sel_index == '\x02') {
    payload[0] = 0xff;
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_cancel,payload,1);
    tip_text = TIPS_SETTING_SPEED_MON_ID_SUCCESS;
    duration_ms = 7000;
    wait_key = 0;
  }
  else {
    if (sel_index != '\x03') {
      if (sel_index != '\x01') goto LAB_0041b6ac;
      module_state_errno_fault_get(fault_buf);
      if (((((((fault_mask & k_module_fault_mask) != 0) && (tmp_i = module_state_errno_get(1), tmp_i != k_module_errno_absent)) &&
            (tmp_i = module_state_errno_get(2), tmp_i != k_module_errno_absent)) &&
           ((tmp_i = module_state_errno_get(3), tmp_i != k_module_errno_absent &&
            (tmp_i = module_state_errno_get(4), tmp_i != k_module_errno_absent)))) &&
          ((tmp_i = module_state_errno_get(5), tmp_i != k_module_errno_absent &&
           ((tmp_i = module_state_errno_get(6), tmp_i != k_module_errno_absent &&
            (tmp_i = module_state_errno_get(7), tmp_i != k_module_errno_absent)))))) &&
         ((tmp_i = module_state_errno_get(8), tmp_i != k_module_errno_absent &&
          (tmp_i = module_state_errno_get(9), tmp_i != k_module_errno_absent)))) {
        tmp_i = module_state_errno_get(10);
        duration_ms = 2000;
        if (tmp_i != k_module_errno_absent) {
          tip_text = TIPS_SETTING_ARMOR_CONFLICT;
          goto LAB_0041b69c;
        }
      }
      payload[0] = 0xff;
      protocol_sendcfg_receiver(cfg_buf,2,7,0x1f);
      protocol_sendcfg_attr(cfg_buf,1,0,0,0);
      protocol_sendcfg_version(cfg_buf,1);
      protocol_send(cfg_buf,k_cmd_armor_id_set,payload,1);
      UiTipsPic(page,TIPS_SETTING_ARMOR_ID_SUCCESS,&k_ui_tips_armor_id_success_pic,5000,1);
      armon_set_autoid_state(5);
      goto LAB_0041b6ac;
    }
    event_subscribe(ui_list_subs,k_cmd_imu_calib_start,0x12,0,imu_calib_ack_handle);
    protocol_sendcfg_receiver(cfg_buf,3,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,2,k_imu_calib_attr_interval_ms,1,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_imu_calib_start,&payload_byte,1);
    tip_text = TIPS_COMPASS_CALIBRATING;
    duration_ms = 5000;
LAB_0041b69c:
    wait_key = 1;
  }
  UiTips(page,tip_text,duration_ms,wait_key);
LAB_0041b6ac:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}


