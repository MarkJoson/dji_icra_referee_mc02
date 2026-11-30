/* Cluster: autotest
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00429ec0_FUN_00429ec0 BYTES=551 SHA256=092d4565398d819b9a5519c22705017bb3b5f14d2e87bc9690920d53914b2f36 ===== */
/* 00429ec0 case_autotest_set_robotid_type (was FUN_00429ec0) */
void case_autotest_set_robotid_type(undefined1 *payload,char *status_out,undefined2 *reply_len) __asm__("FUN_00429ec0");
void case_autotest_set_robotid_type(undefined1 *payload,char *status_out,undefined2 *reply_len)

{
  undefined1 robot_type;
  int save_ret;
  
  robot_type = payload[1];
  sysparam_set_robotid(*payload);
  sysparam_set_robottype(robot_type);
  camera_update_channel();
  save_ret = sysparam_save();
  *reply_len = 1;
  *status_out = -(save_ret != 0);
  return;
}



/* ===== UNIT END 00429ec0_FUN_00429ec0 ===== */
/* ===== UNIT BEGIN 00429f28_case_autotest_attr_id_type_loop BYTES=224 SHA256=e6461ff8a03a8cd23a7ddce313a109d9a37c2cf2d536f47a338259c2f5ad5395 ===== */
/* 00429f28 case_autotest_attr_id_type_loop */

void case_autotest_attr_id_type_loop(void)

{
  g_autotest_attr_robot_id._0_1_ = sysparam_get_robotid();
  g_autotest_attr_robot_type = sysparam_get_robottype();
  return;
}



/* ===== UNIT END 00429f28_case_autotest_attr_id_type_loop ===== */
/* ===== UNIT BEGIN 00429f58_add_case_autotest_attr_id_type BYTES=644 SHA256=d75b0365f2a2ade77307a7dbde6ab6e1bb700418ce90a380f8202b172b21d936 ===== */
/* 00429f58 add_case_autotest_attr_id_type */

void add_case_autotest_attr_id_type(void)

{
  p_autotest_attr_id_type_name = "autotest_attr_id_type";
  p_autotest_attr_id_type_ops_cases = &k_autotest_attr_id_type_ops_cases;
  p_autotest_attr_id_type_obs = &p_autotest_attr_id_type_observables;
  p_autotest_attr_id_type_ops_bitmap_ptr = &g_autotest_attr_id_type_ops_bitmap;
  p_autotest_attr_id_type_obs_bitmap_ptr = &g_autotest_attr_id_type_obs_bitmap;
  g_autotest_attr_id_type_ops_count = 2;
  g_autotest_attr_id_type_obs_count = 2;
  g_autotest_attr_id_type_reserved = 0;
  add_test_table_info(&p_autotest_attr_id_type_name);
  return;
}



/* ===== UNIT END 00429f58_add_case_autotest_attr_id_type ===== */
/* ===== UNIT BEGIN 0042a0c8_case_autotest_link_test_loop BYTES=554 SHA256=f3f9341880175604ea6f14ea684eb85984384dce51fbefa5a300cb9db9e10f38 ===== */
/* 0042a0c8 case_autotest_link_test_loop */

void case_autotest_link_test_loop(void)

{
  void *copy_ptr;
  undefined1 results_buf [80];
  
  if (g_autotest_link_test_handle != 0) {
    protocol_link_test_get_results(results_buf);
    copy_ptr = memcpy(&g_autotest_link_test_results,results_buf,0x50);
    if ((*(int_u *)((int)copy_ptr + 0x24) == g_autotest_link_test_expected_code) && (*(int_u *)((int)copy_ptr + 0x3c) == 0)) {
      protocol_link_test_relase(g_autotest_link_test_handle);
      g_autotest_link_test_handle = 0;
    }
  }
  return;
}



/* ===== UNIT END 0042a0c8_case_autotest_link_test_loop ===== */
/* ===== UNIT BEGIN 0042a150_add_case_autotest_link_test_case BYTES=637 SHA256=bad12fda1c8229a34a5851229b6ef698e1e6cdb31473340d5579ac3c4fbb32d2 ===== */
/* 0042a150 add_case_autotest_link_test_case */

void add_case_autotest_link_test_case(void)

{
  p_autotest_link_test_name = "protocol_auto";
  p_autotest_link_test_ops_cases = link_test_ops_cases;
  p_autotest_link_test_obs = &p_autotest_link_test_observables;
  p_autotest_link_test_ops_bitmap_ptr = &g_autotest_link_test_ops_bitmap;
  p_autotest_link_test_obs_bitmap_ptr = &g_autotest_link_test_obs_bitmap;
  g_autotest_link_test_ops_count = 8;
  g_autotest_link_test_obs_count = 3;
  g_autotest_link_test_reserved = 0;
  memset(&g_autotest_link_test_results,0,0x50);
  add_test_table_info(&p_autotest_link_test_name);
  return;
}



/* ===== UNIT END 0042a150_add_case_autotest_link_test_case ===== */
/* ===== UNIT BEGIN 0042a228_case_autotest_temp_loop BYTES=686 SHA256=4e8fcc70daa631bdd41ca24deee77cdce044ef8617b1b48e9ccb6dd9a77e6d65 ===== */
/* 0042a228 case_autotest_temp_loop */

void case_autotest_temp_loop(void)

{
  undefined4 chassis_rounded;
  undefined4 gimbal_rounded;
  undefined4 shooter_rounded;
  
  chassis_rounded = __addsf3(chassis_power,k_common_round_half_f);
  chassis_power = chassis_rounded;
  gimbal_rounded = __addsf3(gimbal_power,k_common_round_half_f);
  gimbal_power = gimbal_rounded;
  shooter_rounded = __addsf3(shooter_power,k_common_round_half_f);
  shooter_power = shooter_rounded;
  obse_str = chassis_rounded;
  g_autotest_temp_gimbal_value = __addsf3(gimbal_rounded,k_ui_cap_info_unit_f);
  g_autotest_temp_shooter_value = __addsf3(shooter_rounded,k_autotest_temp_shooter_step);
  return;
}



/* ===== UNIT END 0042a228_case_autotest_temp_loop ===== */
/* ===== UNIT BEGIN 0042a2e4_add_case_autotest_temp_case BYTES=499 SHA256=458e83558ab42509ad96320195a61237d67ad11efc172053eb77ad654ba9683d ===== */
/* 0042a2e4 add_case_autotest_temp_case */

void add_case_autotest_temp_case(void)

{
  p_autotest_temp_name = "autotest_temp";
  p_autotest_temp_ops_cases = power_ops_cases;
  p_autotest_temp_obs = &power_obses;
  p_autotest_temp_ops_bitmap_ptr = &g_autotest_temp_ops_bitmap;
  p_autotest_temp_obs_bitmap_ptr = &g_autotest_temp_obs_bitmap;
  g_autotest_temp_ops_count = 5;
  g_autotest_temp_obs_count = 4;
  g_autotest_temp_reserved = 0;
  add_test_table_info(&p_autotest_temp_name);
  return;
}



/* ===== UNIT END 0042a2e4_add_case_autotest_temp_case ===== */
/* ===== UNIT BEGIN 0042a36c_FUN_0042a36c BYTES=401 SHA256=518c8d2617b255b041552a24747007fb2d12316513ceb8b61a8fe27b23ae74d4 ===== */
/* 0042a36c case_autotest_copy_payload (was FUN_0042a36c) */
void case_autotest_copy_payload(byte *payload,undefined1 *status_out,undefined2 *reply_len) __asm__("FUN_0042a36c");
void case_autotest_copy_payload(byte *payload,undefined1 *status_out,undefined2 *reply_len)

{
  undefined1 scratch [132];
  
  memcpy(scratch,payload + 1,(uint)*payload);
  *reply_len = 1;
  *status_out = 0;
  return;
}



/* ===== UNIT END 0042a36c_FUN_0042a36c ===== */
/* ===== UNIT BEGIN 0042a3bc_FUN_0042a3bc BYTES=672 SHA256=af78c18b50d5d2c0cc1e8a61e6a339ca86d9994ab6da18407773f3b63778dee4 ===== */
/* 0042a3bc case_autotest_wifi_scan (was FUN_0042a3bc) */
void case_autotest_wifi_scan(undefined4 unused,undefined1 *status_out,undefined2 *reply_len) __asm__("FUN_0042a3bc");
void case_autotest_wifi_scan(undefined4 unused,undefined1 *status_out,undefined2 *reply_len)

{
  int scan_status;
  undefined1 result;
  int next_idx;
  
  WIFI_StartScanSsid();
  scan_status = WIFI_GetScanStatus();
  result = 1;
  if (scan_status == 2) {
    scan_status = 0;
    do {
      next_idx = scan_status + 1;
      WIFI_GetScanSsid(scan_status);
      scan_status = next_idx;
    } while (next_idx != 0x10);
    result = 0;
  }
  *reply_len = 1;
  *status_out = result;
  return;
}



/* ===== UNIT END 0042a3bc_FUN_0042a3bc ===== */
/* ===== UNIT BEGIN 0042a43c_add_case_autotest_wifi BYTES=516 SHA256=d7f28d90d19d553347c658cade59ac12e4a5bb4358c17ecc03a524e10f8bd702 ===== */
/* 0042a43c add_case_autotest_wifi */

void add_case_autotest_wifi(void)

{
  p_autotest_wifi_name = "autotest_wifi";
  p_autotest_wifi_ops_cases = &k_autotest_wifi_ops_cases;
  p_autotest_wifi_obs = &p_autotest_wifi_observables;
  p_autotest_wifi_ops_bitmap_ptr = &g_autotest_wifi_ops_bitmap;
  p_autotest_wifi_obs_bitmap_ptr = &g_autotest_wifi_obs_bitmap;
  g_autotest_wifi_ops_count = 5;
  g_autotest_wifi_obs_count = 1;
  g_autotest_wifi_reserved = 0;
  add_test_table_info(&p_autotest_wifi_name);
  return;
}



/* ===== UNIT END 0042a43c_add_case_autotest_wifi ===== */
/* ===== UNIT BEGIN 0042a4e0_FUN_0042a4e0 BYTES=1710 SHA256=8e3f6ebe828a1102e44be4d6e34f35040277bf2eae960e12cdfe79419ff76cd3 ===== */
/* 0042a4e0 rm_autotest_thread (was FUN_0042a4e0) */
void rm_autotest_thread(void) __asm__("FUN_0042a4e0");
void rm_autotest_thread(void)

{
  bool tick_done;
  bool send_observables;
  short countdown;
  undefined1 time_snap [8];
  
  event_subscriber_init(&g_autotest_event_subscriber,0);
  event_subscribe(&g_autotest_event_subscriber,0xe1,0x75,6,req_get_obse_item_info);
  event_subscribe(&g_autotest_event_subscriber,0xe3,0x75,6,req_get_case_item_info);
  event_subscribe(&g_autotest_event_subscriber,0xe5,0x75,6,req_get_group_info);
  event_subscribe(&g_autotest_event_subscriber,0xe7,0x75,6,req_get_module_info);
  event_subscribe(&g_autotest_event_subscriber,0xe9,0x75,6,req_get_modules_num);
  event_subscribe(&g_autotest_event_subscriber,0xeb,0x75,6,req_enter_exit_autotest_mode);
  event_subscribe(&g_autotest_event_subscriber,0xed,0x75,6,set_module_obse_send_frequency);
  event_subscribe(&g_autotest_event_subscriber,0xef,0x75,6,set_case_data);
  event_subscribe(&g_autotest_event_subscriber,0x30,0x12,2,rm_autotest_set_forword_cb);
  countdown = 5;
  add_case_autotest_temp_case();
  send_observables = true;
  add_case_autotest_link_test_case();
  add_case_autotest_attr_id_type();
  check_auto_test_system();
  get_systemtime(1,time_snap);
  do {
    event_msg_process(&g_autotest_event_subscriber);
    tick_done = countdown == 0;
    countdown = countdown + -1;
    if (tick_done) {
      countdown = 5;
      case_autotest_temp_loop();
      case_autotest_link_test_loop();
      case_autotest_attr_id_type_loop();
    }
    if (!send_observables) {
      send_autotest_observables();
    }
    send_observables = !send_observables;
    sleepms_until(1,time_snap,10);
  } while( true );
}



/* ===== UNIT END 0042a4e0_FUN_0042a4e0 ===== */
/* ===== UNIT BEGIN 0042a704_FUN_0042a704 BYTES=269 SHA256=72e35b59cd6c42b03c2eb1b873d31713c40cbf61de0895acb4a73d0037a09047 ===== */
/* 0042a704 rm_autotest_set_forword_cb (was FUN_0042a704) */
void rm_autotest_set_forword_cb(undefined4 unused,int pkt) __asm__("FUN_0042a704");
void rm_autotest_set_forword_cb(undefined4 unused,int pkt)

{
  set_forword_mode(*(undefined1 *)(pkt + 0xf));
  return;
}



/* ===== UNIT END 0042a704_FUN_0042a704 ===== */
/* ===== UNIT BEGIN 00444020_FUN_00444020 BYTES=3357 SHA256=bdf388c9105acf6c98506407645acf8676f66ca731b5e8f07ec55cde99acf9a9 ===== */
/* 00444020 autotest_case_value_check (was FUN_00444020) */

#define k_autotest_name_max 0x1e /* max observable name length */
#define k_autotest_type_none 0xff /* type 0xff disables the check */
#define k_autotest_type_max 10 /* highest observable type id (10 aliases u8) */
undefined4 autotest_case_value_check(int case_desc) __asm__("FUN_00444020");
undefined4 autotest_case_value_check(int case_desc)

{
  size_t name_len;
  int cmp_rc;
  undefined4 low_min_lo;
  undefined4 low_min_hi;
  undefined4 bound_hi_word0;
  undefined4 bound_hi_word1;
  undefined4 bound_lo_word0;
  undefined4 bound_lo_word1;
  undefined4 high_max_lo;
  undefined4 high_max_hi;
  uint type_id;
  
  if (*(char **)(case_desc + 8) == (char *)0x0) {
    return 0;
  }
  /* Validate an observable value against the type's numeric range, then dispatch to the encoder table. */
  name_len = strlen(*(char **)(case_desc + 8));
  if (k_autotest_name_max < name_len) {
    return 0;
  }
  type_id = (uint)*(byte *)(case_desc + 0xc);
  if (type_id == k_autotest_type_none) {
    return 0;
  }
  bound_lo_word1 = *(undefined4 *)(case_desc + 0x14);
  bound_lo_word0 = *(undefined4 *)(case_desc + 0x10);
  bound_hi_word1 = *(undefined4 *)(case_desc + 0x1c);
  bound_hi_word0 = *(undefined4 *)(case_desc + 0x18);
  cmp_rc = __gtdf2(bound_lo_word0,bound_lo_word1,bound_hi_word0,bound_hi_word1);
  if (0 < cmp_rc) {
    return 0;
  }
  switch(type_id) {
  case 0:
  case k_autotest_type_max:
    high_max_lo = k_autotest_obs_u8_max_hi;
    high_max_hi = k_autotest_obs_u8_max_lo;
    break;
  case 1:
    high_max_lo = k_autotest_obs_u16_max_hi;
    high_max_hi = k_autotest_obs_u16_max_lo;
    break;
  case 2:
    high_max_lo = k_autotest_obs_u32_max_hi;
    high_max_hi = k_autotest_obs_u32_max_lo;
    break;
  case 3:
    high_max_lo = k_autotest_obs_u64_max_hi;
    high_max_hi = k_autotest_obs_u64_max_lo;
    break;
  case 4:
    low_min_lo = k_autotest_obs_i8_min_hi;
    low_min_hi = k_autotest_obs_i8_min_lo;
    high_max_lo = k_autotest_obs_i8_max_hi;
    high_max_hi = k_autotest_obs_i8_max_lo;
    goto LAB_004441bc;
  case 5:
    low_min_lo = k_autotest_obs_i16_min_hi;
    low_min_hi = k_autotest_obs_i16_min_lo;
    high_max_lo = k_autotest_obs_i16_max_hi;
    high_max_hi = k_autotest_obs_i16_max_lo;
    goto LAB_004441bc;
  case 6:
  case 8:
    low_min_lo = k_autotest_obs_i32_min_hi;
    low_min_hi = k_autotest_obs_i32_min_lo;
    high_max_lo = k_autotest_obs_i32_max_hi;
    high_max_hi = k_autotest_obs_i32_max_lo;
    goto LAB_004441bc;
  case 7:
  case 9:
    low_min_lo = k_autotest_obs_i64_min_hi;
    low_min_hi = k_autotest_obs_i64_min_lo;
    high_max_lo = k_autotest_obs_i64_max_hi;
    high_max_hi = k_autotest_obs_i64_max_lo;
    goto LAB_004441bc;
  default:
    high_max_lo = 0;
    high_max_hi = 0;
  }
  low_min_lo = 0;
  low_min_hi = 0;
LAB_004441bc:
  cmp_rc = __ltdf2(bound_lo_word0,bound_lo_word1,low_min_lo,low_min_hi);
  if (((cmp_rc < 0) || (cmp_rc = __gtdf2(bound_hi_word0,bound_hi_word1,high_max_lo,high_max_hi), 0 < cmp_rc)) || (k_autotest_type_max < type_id)) {
    return 0;
  }
                    /* WARNING: Could not emulate address calculation at 0x004441fc */
                    /* WARNING: Treating indirect jump as call */
  bound_hi_word0 = (*(code *)(&p_autotest_observable_encode_table)[type_id])();
  return bound_hi_word0;
}



/* ===== UNIT END 00444020_FUN_00444020 ===== */
/* ===== UNIT BEGIN 004444b0_FUN_004444b0 BYTES=966 SHA256=2ed575dbe96f66f31843c8866896a55c81d051d7d1c7ce95747beb28b335927a ===== */
/* 004444b0 autotest_value_copy (was FUN_004444b0) */
undefined4 autotest_value_copy(undefined1 *dst,undefined1 *src,undefined4 type_id) __asm__("FUN_004444b0");
undefined4 autotest_value_copy(undefined1 *dst,undefined1 *src,undefined4 type_id)

{
  undefined4 copied_len;
  
  /* Copy an observable value whose width depends on the type id; return the width. */
  if ((dst == (undefined1 *)0x0) || (src == (undefined1 *)0x0)) {
switchD_004444e0_default:
    copied_len = 0;
  }
  else {
    switch(type_id) {
    case 0:
    case 4:
      *dst = *src;
      copied_len = 1;
      break;
    case 1:
    case 5:
      *dst = *src;
      dst[1] = src[1];
      copied_len = 2;
      break;
    case 2:
    case 6:
    case 8:
      memcpy(dst,src,4);
      copied_len = 4;
      break;
    case 3:
    case 7:
    case 9:
      memcpy(dst,src,8);
      copied_len = 8;
      break;
    default:
      goto switchD_004444e0_default;
    }
  }
  return copied_len;
}



/* ===== UNIT END 004444b0_FUN_004444b0 ===== */
/* ===== UNIT BEGIN 00444550_FUN_00444550 BYTES=1434 SHA256=573d9d41e2c5a6652a2ed513a4412c2554962c1fa34ad71192b9fad02d50a3c4 ===== */
/* 00444550 autotest_case_check (was FUN_00444550) */

#define k_autotest_name_max 0x1e /* max observable name length */
#define k_autotest_type_unset (-1) /* type byte meaning "unset" */
bool autotest_case_check(int_u *case_desc,int has_value) __asm__("FUN_00444550");
bool autotest_case_check(int_u *case_desc,int has_value)

{
  char str_value_type;
  int check_rc;
  size_t str_len;
  char *str_value;
  
  if (has_value == 0) {
    if (*case_desc != 0) {
      return false;
    }
    if (case_desc[2] == 0) goto LAB_0044459c;
  }
  else if (*case_desc == 0) {
    if (case_desc[2] != 0) {
      return false;
    }
LAB_0044459c:
    if (*(char *)(case_desc + 3) != k_autotest_type_unset) {
      return false;
    }
    goto LAB_004445d4;
  }
  /* Validate the case descriptor: presence/absence, numeric range, and string field lengths. */
  check_rc = autotest_case_value_check(case_desc);
  if (check_rc == 0) {
    return false;
  }
LAB_004445d4:
  str_value_type = *(char *)(case_desc + 8);
  str_value = (char *)case_desc[9];
  if (str_value_type == k_autotest_type_unset) {
    if (str_value != (char *)0x0) {
      return false;
    }
  }
  else {
    if (str_value == (char *)0x0) {
      return false;
    }
    str_len = strlen(str_value);
    if (k_autotest_name_max < str_len) {
      return false;
    }
  }
  return *(char *)(case_desc + 3) != k_autotest_type_unset || str_value_type != k_autotest_type_unset;
}



/* ===== UNIT END 00444550_FUN_00444550 ===== */
/* ===== UNIT BEGIN 00444648_FUN_00444648 BYTES=914 SHA256=19a9d01ba5bf7156f7059d0c24a83a7bf786c28c299f791100eae0f35f02b8d0 ===== */
/* 00444648 autotest_observable_check (was FUN_00444648) */

#define k_autotest_obs_name_len 0x1f /* observable name length bound */
#define k_autotest_obs_value_len 0x100 /* observable value length bound */
#define k_autotest_type_unset (-1) /* type byte meaning "unset" */
bool autotest_observable_check(int_u *obs) __asm__("FUN_00444648");
bool autotest_observable_check(int_u *obs)

{
  size_t name_len;
  bool valid;
  
  /* An observable is valid when name/value are non-null, short enough, and typed. */
  if ((*obs == 0) || ((char *)obs[2] == (char *)0x0)) {
    valid = false;
  }
  else {
    valid = false;
    name_len = strlen((char *)obs[2]);
    if (((name_len < k_autotest_obs_name_len) && ((char *)obs[1] != (char *)0x0)) &&
       (name_len = strlen((char *)obs[1]), name_len < k_autotest_obs_value_len)) {
      valid = *(char *)(obs + 3) != k_autotest_type_unset;
    }
  }
  return valid;
}



/* ===== UNIT END 00444648_FUN_00444648 ===== */
/* ===== UNIT BEGIN 00444720_check_auto_test_system BYTES=11973 SHA256=af599666e235bf0e1e6eb67149c6ad7ccab4633fc1dcd9fa0a0fd9abaefa30d4 ===== */
extern void dbgv(const char*,unsigned);
/* 00444720 check_auto_test_system */

/* Autotest module table layout and limits. */
#define k_autotest_case_stride 0x30 /* case descriptor bytes */
#define k_autotest_obs_stride 0x10 /* observable descriptor bytes */
#define k_autotest_mod_info_stride 0x10 /* module info record bytes */
#define k_autotest_module_max 0x1e /* module info slots (and final-pass inner bound) */
#define k_autotest_module_type_max 0x33 /* module type ids must be below this */
#define k_autotest_name_max 0x100 /* module name length bound */
#define k_autotest_case_name_max 0xff /* case name length bound */
#define k_autotest_case_cnt_off 0x14 /* test descriptor case count (u16) */
#define k_autotest_obs_cnt_off 0x16 /* test descriptor observable count (u16) */
#define k_autotest_type_unset (-1) /* type byte meaning "unset" */
#define k_autotest_bitmap_shift 3 /* enabled-bitmap byte index shift */
#define k_autotest_bitmap_mask 7 /* enabled-bitmap bit mask */
#define k_autotest_status_ok 1 /* module status: passed */
#define k_autotest_status_fail 2 /* module status: failed */

void check_auto_test_system(void)

{
  char cur_status; /* current module status byte in final pass (was cVar1) */
  ushort group_count; /* case/observable count of the current test (was uVar2) */
  bool prev_type_set; /* previous duplicate case had a concrete type (was bVar3) */
  bool prev_str_type_set; /* previous duplicate case had a concrete string type (was bVar4) */
  bool type_set; /* current case concrete-type flag (was bVar5) */
  size_t name_len; /* strlen result (was sVar6) */
  int tab_base; /* case/observable record array base or check result (was iVar7) */
  int check_rc; /* strcmp/check return code or observable record pointer (was iVar8) */
  byte *p_bitmap_byte; /* enabled-mark bitmap byte (was pbVar9) */
  int cmp_rc; /* strcmp result in observable scan (was iVar10) */
  int test_desc; /* test descriptor pointer; byte offset in final pass (was iVar11) */
  char *module_name; /* module name under test (was __s1) */
  char *other_module_name; /* candidate duplicate module name (was __s2) */
  int item_rec; /* case/observable record pointer or check result (was iVar12) */
  int_u *p_module_info; /* current module info record (was piVar13) */
  undefined4 *p_test_desc; /* current test descriptor (was puVar14) */
  undefined4 *p_test_slot; /* test table slot cursor (was puVar15) */
  uint group_start; /* group start index; module index in final pass (was uVar16) */
  char *p_name; /* case name; module status byte cursor in final pass (was pcVar17) */
  int_u *p_case; /* case descriptor (was piVar18) */
  uint obs_scan; /* observable scan index (was uVar19) */
  uint scan_idx; /* duplicate-scan index / module index (was uVar20) */
  undefined4 has_value; /* autotest_case_check value-present flag (was uVar21) */
  
  do {
    p_test_slot = &g_autotest_test_tab;
    p_module_info = &g_autotest_module_info_tab;
    p_test_desc = (undefined4 *)*p_test_slot;
    if (p_test_desc != (undefined4 *)0x0) {
      *p_module_info = (int)p_test_desc;
      *(undefined2 *)(p_module_info + 1) = 0;
      *(undefined2 *)((int)p_module_info + 6) = 0;
      if (((char *)*p_test_desc != (char *)0x0) && (name_len = strlen((char *)*p_test_desc), name_len < k_autotest_name_max)) {
        test_desc = p_test_desc[1];
        if (*(short_u *)(p_test_desc + 5) == 0) {
          if ((test_desc == 0) && (p_test_desc[3] == 0)) {
LAB_004447e8:
            tab_base = p_test_desc[2];
            if (*(short_u *)((int)p_test_desc + k_autotest_obs_cnt_off) == 0) {
              if ((tab_base == 0) && (p_test_desc[4] == 0)) {
LAB_00444830:
                if (((test_desc != 0) || (tab_base != 0)) && (group_start = 0, *(byte *)(p_test_desc + 6) < k_autotest_module_type_max))
                {
                  while( true ) {
                    test_desc = *p_module_info;
                    group_count = *(ushort *)(test_desc + k_autotest_case_cnt_off);
                    if (group_count <= group_start) break;
                    tab_base = *(int_u *)(test_desc + 4);
                    p_case = (int_u *)(tab_base + group_start * k_autotest_case_stride);
                    p_name = (char *)p_case[1];
                    if (p_name == (char *)0x0) goto LAB_00444b98;
                    name_len = strlen(p_name);
                    scan_idx = 0;
                    if (k_autotest_case_name_max < name_len) goto LAB_00444b98;
                    item_rec = tab_base;
                    for (; scan_idx != group_start; scan_idx = scan_idx + 1 & 0xffff) {
                      if ((((int)(uint)*(byte *)(*(int_u *)(test_desc + 0xc) + (scan_idx >> k_autotest_bitmap_shift)) >>
                            (scan_idx & k_autotest_bitmap_mask) & 1U) != 0) &&
                         (check_rc = strcmp(*(char **)(item_rec + 4),p_name), check_rc == 0))
                      goto LAB_00444b98;
                      item_rec = item_rec + k_autotest_case_stride;
                    }
                    has_value = 1;
                    if (((*p_case == 0) && (p_case[2] != 0)) && (has_value = 0, p_case[10] == 0))
                    goto LAB_00444b98;
                    item_rec = autotest_case_check(p_case,has_value);
                    scan_idx = group_start + 1;
                    if (item_rec == 0) goto LAB_00444b98;
                    prev_type_set = *(char *)(p_case + 3) == k_autotest_type_unset;
                    prev_str_type_set = *(char *)(p_case + 8) == k_autotest_type_unset;
                    while (scan_idx = scan_idx & 0xffff, scan_idx != group_count) {
                      item_rec = tab_base + scan_idx * k_autotest_case_stride;
                      if (*(char **)(item_rec + 4) == (char *)0x0) goto LAB_00444b98;
                      check_rc = strcmp(p_name,*(char **)(item_rec + 4));
                      if (check_rc != 0) break;
                      check_rc = autotest_case_check(item_rec,has_value);
                      if (check_rc == 0) goto LAB_00444b98;
                      if (*(char *)(item_rec + 0xc) == k_autotest_type_unset) {
                        type_set = true;
                      }
                      else {
                        type_set = false;
                        if (prev_type_set) goto LAB_00444b98;
                      }
                      prev_type_set = type_set;
                      if (*(char *)(item_rec + 0x20) == k_autotest_type_unset) {
                        prev_str_type_set = true;
                        scan_idx = scan_idx + 1;
                      }
                      else {
                        if (prev_str_type_set) goto LAB_00444b98;
                        scan_idx = scan_idx + 1;
                        prev_str_type_set = false;
                      }
                    }
                    *(short_u *)(p_module_info + 1) = *(short_u *)(p_module_info + 1) + 1;
                    p_bitmap_byte = (byte *)(*(int_u *)(test_desc + 0xc) + (group_start >> k_autotest_bitmap_shift));
                    *p_bitmap_byte = (byte)(1 << (group_start & k_autotest_bitmap_mask)) | *p_bitmap_byte;
                    group_start = scan_idx;
                  }
                  group_start = 0;
                  while( true ) {
                    test_desc = *p_module_info;
                    group_count = *(ushort *)(test_desc + k_autotest_obs_cnt_off);
                    if (group_count <= group_start) break;
                    item_rec = *(int_u *)(test_desc + 8);
                    check_rc = item_rec + group_start * k_autotest_obs_stride;
                    tab_base = autotest_observable_check(check_rc);
                    if (tab_base == 0) goto LAB_00444b98;
                    tab_base = item_rec;
                    for (scan_idx = 0; obs_scan = group_start, scan_idx != group_start; scan_idx = scan_idx + 1 & 0xffff
                        ) {
                      if ((((int)(uint)*(byte *)(*(int_u *)(test_desc + 0x10) + (scan_idx >> k_autotest_bitmap_shift)) >>
                            (scan_idx & k_autotest_bitmap_mask) & 1U) != 0) &&
                         (cmp_rc = strcmp(*(char **)(tab_base + 4),*(char **)(check_rc + 4)), cmp_rc == 0)
                         ) goto LAB_00444b98;
                      tab_base = tab_base + k_autotest_obs_stride;
                    }
                    while( true ) {
                      obs_scan = obs_scan + 1 & 0xffff;
                      if (obs_scan == group_count) break;
                      tab_base = item_rec + obs_scan * k_autotest_obs_stride;
                      p_name = *(char **)(tab_base + 4);
                      if (p_name == (char *)0x0) goto LAB_00444b98;
                      cmp_rc = strcmp(*(char **)(check_rc + 4),p_name);
                      if (cmp_rc != 0) break;
                      tab_base = autotest_observable_check(tab_base);
                      if (tab_base == 0) goto LAB_00444b98;
                    }
                    *(short_u *)((int)p_module_info + 6) = *(short_u *)((int)p_module_info + 6) + 1;
                    p_bitmap_byte = (byte *)(*(int_u *)(test_desc + 0x10) + (group_start >> k_autotest_bitmap_shift));
                    *p_bitmap_byte = (byte)(1 << (group_start & k_autotest_bitmap_mask)) | *p_bitmap_byte;
                    group_start = obs_scan;
                  }
                  *(undefined1 *)(p_module_info + 2) = k_autotest_status_ok;
                  *(undefined1 *)((int)p_module_info + 9) = *(undefined1 *)(p_test_desc + 6);
                  g_autotest_module_ok_cnt = g_autotest_module_ok_cnt + 1;
                  goto LAB_00444bb0;
                }
              }
            }
            else if ((tab_base != 0) && (p_test_desc[4] != 0)) goto LAB_00444830;
          }
        }
        else if ((test_desc != 0) && (p_test_desc[3] != 0)) goto LAB_004447e8;
      }
LAB_00444b98:
      g_autotest_module_fail_cnt = g_autotest_module_fail_cnt + 1;
      *(undefined1 *)(p_module_info + 2) = k_autotest_status_fail;
    }
LAB_00444bb0:
    p_test_slot = p_test_slot + 1;
    p_module_info = p_module_info + 4;
    if (p_test_slot == &g_autotest_mode) {
      p_name = &g_autotest_module_status_tab;
      group_start = 1;
      do {
        if (*p_name != '\0') {
          for (scan_idx = group_start; scan_idx != k_autotest_module_max; scan_idx = scan_idx + 1 & 0xffff) {
            test_desc = scan_idx * k_autotest_mod_info_stride;
            if (((((&g_autotest_module_status_tab)[test_desc] != '\0') &&
                 ((cur_status = *p_name, cur_status == '\x01' || ((&g_autotest_module_status_tab)[test_desc] == '\x01')))) &&
                (*(undefined4 **)(p_name + -8) != (undefined4 *)0x0)) &&
               ((((undefined4 *)(&g_autotest_module_info_tab)[scan_idx * 4] != (undefined4 *)0x0 &&
                 (module_name = (char *)**(undefined4 **)(p_name + -8), module_name != (char *)0x0)) &&
                ((other_module_name = *(char **)(&g_autotest_module_info_tab)[scan_idx * 4], other_module_name != (char *)0x0 &&
                 (tab_base = strcmp(module_name,other_module_name), tab_base == 0)))))) {
              if (cur_status == '\x01') {
                *p_name = '\x02';
                g_autotest_module_ok_cnt = g_autotest_module_ok_cnt + -1;
                g_autotest_module_fail_cnt = g_autotest_module_fail_cnt + 1;
              }
              if ((&g_autotest_module_status_tab)[test_desc] == '\x01') {
                (&g_autotest_module_status_tab)[test_desc] = k_autotest_status_fail;
                g_autotest_module_ok_cnt = g_autotest_module_ok_cnt + -1;
                g_autotest_module_fail_cnt = g_autotest_module_fail_cnt + 1;
              }
            }
          }
        }
        group_start = group_start + 1 & 0xffff;
        p_name = p_name + k_autotest_mod_info_stride;
      } while (group_start != 0x1f);
      return;
    }
  } while( true );
}



/* ===== UNIT END 00444720_check_auto_test_system ===== */
/* ===== UNIT BEGIN 00444d70_req_enter_exit_autotest_mode BYTES=2021 SHA256=e7f9a1143e8e48ceaabaf5c6b5f2651aeb1abc050bf5eb2d428583c0435c1423 ===== */
/* 00444d70 req_enter_exit_autotest_mode */

#define k_autotest_reply_kind 3 /* reply kind: auto-test mode */
#define k_autotest_status_stride 0x10 /* module status table stride */
#define k_autotest_status_tab_end 0x1897b7c /* end of module status table */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */
#define k_autotest_reply_len 0x14 /* mode reply payload length */
#define k_proto_cmd_autotest_mode 0xec /* protocol cmd: enter/exit auto-test */

void req_enter_exit_autotest_mode(undefined4 proto_ctx,int request)

{
  char *p_status;
  unsigned char __pad16[16]; unsigned char __frame[252];
#define reply_status (*( undefined1 * )( __frame + 0 ))
#define reply_kind (*( undefined4 * )( __frame + 1 ))

  undefined1 env_name_buf [103];
  undefined1 cfg_hdr [28];
  
  /* Enter, exit, or query auto-test mode and answer with a status/kind payload. */
  reply_status = 0;
  reply_kind = k_autotest_reply_kind;
  memcpy(env_name_buf,"RM_MC_AUTOTEST_",0xf);
  if (*(char *)(request + 0xf) == '\0') {
    if (g_autotest_mode == 0) {
      reply_status = 2;
    }
    else {
      g_autotest_mode = 0;
    }
  }
  else if (g_autotest_mode == 0) {
    g_autotest_mode = 1;
    g_autotest_receiver_ctx._0_1_ = *(undefined1 *)(request + 8);
    g_autotest_receiver_ctx._1_1_ = *(undefined1 *)(request + 9);
    p_status = &g_autotest_module_status_tab;
    do {
      if (*p_status == '\x01') {
        p_status[1] = *(char *)(*(int_u *)(p_status + -8) + 0x18);
      }
      p_status = p_status + k_autotest_status_stride;
    } while (p_status != (char *)k_autotest_status_tab_end);
  }
  else {
    reply_status = 1;
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_mode,&reply_status,k_autotest_reply_len);
  return;
}



/* ===== UNIT END 00444d70_req_enter_exit_autotest_mode ===== */
/* ===== UNIT BEGIN 00444e90_req_get_modules_num BYTES=1032 SHA256=eed320468de7d8b3d101e5c32be372722892480e55ef8d72be19e049af071f67 ===== */
/* 00444e90 req_get_modules_num */

#define k_proto_cmd_autotest_modules_num 0xea /* protocol cmd: module pass/fail counts */
#define k_autotest_modules_num_len 4 /* two u16 counters */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_modules_num(undefined4 proto_ctx,int request)

{
  undefined1 cfg_hdr [24];
  unsigned char __pad16[16]; unsigned char __frame[250];
#define ok_count (*( undefined2 * )( __frame + 0 ))
#define fail_count (*( undefined2 * )( __frame + 2 ))

  /* Reply with the passed/failed module counters. */
  ok_count = g_autotest_module_ok_cnt;
  fail_count = g_autotest_module_fail_cnt;
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_modules_num,&ok_count,k_autotest_modules_num_len);
  return;
}



/* ===== UNIT END 00444e90_req_get_modules_num ===== */
/* ===== UNIT BEGIN 00444eec_req_get_module_info BYTES=3620 SHA256=93494e56a2a70d29d692708af125e2ebdada65a5b0884c45c5f3598e94b414af ===== */
/* 00444eec req_get_module_info */

#define k_autotest_module_info_reply_size 0x6c /* reply buffer bytes */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_name_max 0xff /* module name length bound */
#define k_proto_cmd_autotest_module_info 0xe8 /* protocol cmd: module info */
#define k_autotest_status_stride 0x10 /* module status table stride */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_module_info(undefined4 proto_ctx,int request)

{
  uint scan_idx;
  size_t name_len;
  uint module_idx;
  uint remaining;
  char *name_str;
  size_t copy_len;
  int reply_len;
  undefined4 *p_module_info;
  unsigned char __pad16[16]; unsigned char __frame[271];
#define reply_word (*( undefined4 * )( __frame + 0 ))
#define group_cnt (*( undefined2 * )( __frame + 4 ))
#define obs_cnt (*( undefined2 * )( __frame + 6 ))

  undefined1 name_buf [100];
  undefined1 cfg_hdr [32];
  
  /* Walk the module table and return one module name plus group/observable counts. */
  memset(&reply_word,0,k_autotest_module_info_reply_size);
  remaining = (uint)*(ushort *)(request + 0xf);
  scan_idx = 0;
  if (remaining < (uint)g_autotest_module_ok_cnt + (uint)g_autotest_module_fail_cnt) {
    do {
      module_idx = scan_idx & 0xffff;
      if ((&g_autotest_module_status_tab)[scan_idx * k_autotest_status_stride] != '\0') {
        if (remaining == 0) {
          if ((&g_autotest_module_status_tab)[scan_idx * k_autotest_status_stride] != '\x01') {
            reply_word = CONCAT13(1,reply_word._1_3_);
          }
          goto LAB_00444fb0;
        }
        remaining = remaining - 1 & 0xffff;
      }
      scan_idx = scan_idx + 1;
    } while (scan_idx != k_autotest_module_count);
    module_idx = k_autotest_module_count;
  }
  else {
    reply_word = CONCAT13(2,reply_word._1_3_);
    module_idx = 0;
  }
LAB_00444fb0:
  if (reply_word._0_1_ == '\x02') {
    reply_len = 1;
  }
  else {
    scan_idx = reply_word & 0xff0000ff | module_idx << 8;
    reply_word = scan_idx;
    if (reply_word._0_1_ == '\0') {
      p_module_info = (undefined4 *)(&g_autotest_module_info_tab)[module_idx * 4];
      name_len = strlen((char *)*p_module_info);
      group_cnt = (&g_autotest_module_group_cnt_tab)[module_idx * 8];
      obs_cnt = (&g_autotest_module_obs_cnt_tab)[module_idx * 8];
      reply_word = CONCAT31(reply_word._0_3_,(char)name_len);
      memcpy(name_buf,(void *)*p_module_info,name_len & k_autotest_name_max);
      reply_len = (name_len & k_autotest_name_max) + 8;
    }
    else {
      group_cnt = (&g_autotest_module_group_cnt_tab)[module_idx * 8];
      p_module_info = (undefined4 *)(&g_autotest_module_info_tab)[module_idx * 4];
      obs_cnt = (&g_autotest_module_obs_cnt_tab)[module_idx * 8];
      name_str = (char *)*p_module_info;
      if (name_str != (char *)0x0) {
        name_len = strlen(name_str);
        copy_len = k_autotest_name_max;
        if ((name_len & 0xffff) < k_autotest_name_max) {
          copy_len = name_len & k_autotest_name_max;
        }
        reply_word = CONCAT31(reply_word._0_3_,(char)copy_len);
        memcpy(name_buf,(void *)*p_module_info,copy_len);
      }
      reply_len = (reply_word & k_autotest_name_max) + 8;
    }
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_module_info,&reply_word,reply_len);
  return;
}



/* ===== UNIT END 00444eec_req_get_module_info ===== */
/* ===== UNIT BEGIN 004450dc_req_get_group_info BYTES=4277 SHA256=1bfb5b4228670cd3f4f65f9b501997bb48bb6b20755f1b127fdca5894867751c ===== */
/* 004450dc req_get_group_info */

#define k_autotest_group_reply_size 0x6a /* reply buffer bytes */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_proto_cmd_autotest_group_info 0xe6 /* protocol cmd: group info */
#define k_autotest_stride16 0x10 /* module status / observable entry stride */
#define k_autotest_req_group_off 0x11 /* request field: list-groups selector */
#define k_autotest_req_index_off 0x12 /* request field: item index */
#define k_autotest_byte_mask 0xff /* byte truncation mask */
#define k_autotest_group_stride 0x30 /* group entry stride */
#define k_autotest_reply_hdr_len 6 /* reply header bytes before the name */
#define k_autotest_flag_mask 0x1f /* low 5 bits: flags / bit index mask */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_group_info(undefined4 proto_ctx,int request)

{
  uint scan;
  int p_module_info;
  size_t name_len;
  undefined1 reply_status;
  uint bit_pos;
  uint byte_idx;
  ushort item_count;
  uint row_idx;
  uint row_count;
  int reply_len;
  char *name_str;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define reply_word (*( undefined4 * )( __frame + 0 ))
#define item_offset (*( short_u * )( __frame + 4 ))

  undefined1 name_buf [102];
  undefined1 cfg_hdr [32];
  
  /* Return the group (or observable) bit-range for one module/group index. */
  memset(&reply_word,0,k_autotest_group_reply_size);
  scan = (uint)*(ushort *)(request + 0xf);
  if ((scan < k_autotest_module_count) && ((&g_autotest_module_status_tab)[scan * k_autotest_stride16] == '\x01')) {
    if (*(char *)(request + k_autotest_req_group_off) == '\0') {
      item_count = (&g_autotest_module_obs_cnt_tab)[scan * 8];
    }
    else {
      item_count = (&g_autotest_module_group_cnt_tab)[scan * 8];
    }
    reply_status = 2;
    if (*(ushort *)(request + k_autotest_req_index_off) < item_count) goto LAB_0044517c;
  }
  else {
    reply_status = 1;
  }
  reply_word = CONCAT13(reply_status,reply_word._1_3_);
LAB_0044517c:
  reply_len = 1;
  if (reply_word._0_1_ == '\0') {
    p_module_info = (&g_autotest_module_info_tab)[scan * 4];
    reply_len = *(int_u *)(p_module_info + k_autotest_stride16);
    item_count = *(ushort *)(p_module_info + 0x16);
    if (*(char *)(request + k_autotest_req_group_off) != '\0') {
      reply_len = *(int_u *)(p_module_info + 0xc);
      item_count = *(ushort *)(p_module_info + 0x14);
    }
    row_count = (item_count >> 3) + 1 & k_autotest_byte_mask;
    scan = 0;
    for (byte_idx = 0; row_idx = byte_idx & k_autotest_byte_mask, row_idx < row_count; byte_idx = byte_idx + 1) {
      bit_pos = 0;
      do {
        if (((int)(uint)*(byte *)(reply_len + byte_idx) >> (bit_pos & k_autotest_flag_mask) & 1U) != 0) {
          if (scan == *(ushort *)(request + k_autotest_req_index_off)) {
            reply_word = reply_word & 0xff0000ff | ((byte_idx & 0x1fff) * 8 + bit_pos & 0xffff) << 8;
          }
          else if (scan == *(ushort *)(request + k_autotest_req_index_off) + 1) {
            item_offset = (((ushort)bit_pos & k_autotest_byte_mask) - (short)(reply_word >> 8)) + (short)row_idx * 8;
            goto LAB_00445298;
          }
          scan = scan + 1 & k_autotest_byte_mask;
        }
        bit_pos = bit_pos + 1;
      } while (bit_pos != 8);
    }
LAB_00445298:
    if (row_idx == row_count) {
      item_offset = item_count - (short)(reply_word >> 8);
    }
    scan = reply_word >> 8 & 0xffff;
    if (*(char *)(request + k_autotest_req_group_off) == '\0') {
      name_str = *(char **)(*(int_u *)(p_module_info + 8) + scan * k_autotest_stride16 + 4);
    }
    else {
      name_str = *(char **)(*(int_u *)(p_module_info + 4) + scan * k_autotest_group_stride + 4);
    }
    name_len = strlen(name_str);
    reply_word = CONCAT31(reply_word._0_3_,(char)name_len);
    memcpy(name_buf,name_str,name_len & k_autotest_byte_mask);
    reply_len = (reply_word & k_autotest_byte_mask) + k_autotest_reply_hdr_len;
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_group_info,&reply_word,reply_len);
  return;
}



/* ===== UNIT END 004450dc_req_get_group_info ===== */
/* ===== UNIT BEGIN 00445348_req_get_case_item_info BYTES=8847 SHA256=f87fbe3bbbc46bcf2b0675f8467fb69c1231f37ed90d9ad2325d68bba0106566 ===== */
/* 00445348 req_get_case_item_info */

#define k_autotest_case_reply_size 0x51 /* case-item info reply buffer bytes */
#define k_autotest_module_last_idx 0x1d /* last valid module index */
#define k_autotest_status_stride 0x10 /* module status table index stride */
#define k_autotest_module_info_stride 4 /* module info table index stride */
#define k_autotest_module_mask_off 0xc /* module info field: observable bitmask */
#define k_autotest_module_case_cnt_off 0x14 /* module info field: case count */
#define k_autotest_module_case_tab_off 4 /* module info field: case table pointer */
#define k_autotest_case_stride 0x30 /* case entry stride */
#define k_autotest_item_key_off 4 /* case entry field: key string pointer */
#define k_autotest_item_name_off 8 /* case entry field: display name pointer */
#define k_autotest_item_type_off 0xc /* case entry field: value type id */
#define k_autotest_item_low_off 0x10 /* case entry field: low bound (double/u64) */
#define k_autotest_item_high_off 0x18 /* case entry field: high bound (double/u64) */
#define k_autotest_item_flag_off 0x20 /* case entry field: flag byte */
#define k_autotest_item_aux_off 0x24 /* case entry field: second string (unit/desc) */
#define k_autotest_req_module_off 0xf /* request field: module index */
#define k_autotest_req_item_off 0x11 /* request field: case item index */
#define k_autotest_req_delta_off 0x13 /* request field: case item delta */
#define k_autotest_byte_mask 0xff /* byte truncation mask */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_case_pair_len_u8 2 /* two 1-byte encoded values */
#define k_autotest_case_pair_len_u16 4 /* two 2-byte encoded values */
#define k_autotest_case_pair_len_u32 0xd /* two 4-byte encoded values */
#define k_autotest_case_pair_len_u64 0x15 /* two 8-byte encoded values */
#define k_autotest_case_reply_hdr_len 5 /* status,type,name_len,flag,desc_len */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */
#define k_proto_cmd_autotest_case_item 0xe4 /* protocol cmd: case item info */

void req_get_case_item_info(undefined4 proto_ctx,int request)

{
  byte reply_status;
  int reply_len;
  size_t aux_str_len;
  undefined2 bound_lo_word;
  undefined2 bound_hi_word;
  uint item_idx;
  byte *p_copy_dst;
  uint next_idx;
  int p_case_item;
  undefined4 bound_hi_word0;
  undefined4 bound_hi_word1;
  size_t name_len;
  undefined8 bound_hi_wide;
  unsigned char __pad16[16]; unsigned char __frame[332];
#define reply_buf (*( byte (*)[4] )( __frame + 0 ))
#define reply_desc_len (*( undefined1 * )( __frame + 4 ))
#define reply_val_b0 (*( undefined1 * )( __frame + 5 ))
#define reply_val_b1 (*( undefined1 * )( __frame + 6 ))
#define reply_val_b2 (*( undefined1 * )( __frame + 7 ))
#define reply_val_b3 (*( undefined1 * )( __frame + 8 ))
#define cfg_hdr (*( undefined8 * )( __frame + 88 ))
#define bound_lo_conv (*( undefined8 * )( __frame + 112 ))

  undefined1 reply_val_b4_7 [4];
  undefined1 reply_val_b8_on [75];

  memset(reply_buf,0,k_autotest_case_reply_size);
  item_idx = (uint)*(ushort *)(request + k_autotest_req_item_off);
  next_idx = (uint)*(ushort *)(request + k_autotest_req_module_off);
  reply_status = 1;
  if (k_autotest_module_last_idx < next_idx) {
LAB_00445478:
    reply_buf[0] = reply_status;
    reply_len = 1;
    goto LAB_00445480;
  }
  reply_status = 1;
  if ((&g_autotest_module_status_tab)[next_idx * k_autotest_status_stride] != '\x01') goto LAB_00445478;
  /* reply_len holds the module-info pointer before becoming the reply length. */
  reply_len = (&g_autotest_module_info_tab)[next_idx * k_autotest_module_info_stride];
  p_case_item = *(int_u *)(reply_len + k_autotest_module_case_tab_off);
  reply_status = 2;
  if ((*(ushort *)(reply_len + k_autotest_module_case_cnt_off) <= item_idx) ||
     (reply_status = 2,
     ((int)(uint)*(byte *)(*(int_u *)(reply_len + k_autotest_module_mask_off) + (uint)(*(ushort *)(request + k_autotest_req_item_off) >> 3)) >>
      (item_idx & 7) & 1U) == 0)) goto LAB_00445478;
  next_idx = *(ushort *)(request + k_autotest_req_delta_off) + item_idx & k_autotest_u16_mask;
  if (*(ushort *)(reply_len + k_autotest_module_case_cnt_off) <= next_idx) {
    reply_status = 3;
    goto LAB_00445478;
  }
  if (*(ushort *)(request + k_autotest_req_delta_off) != 0) {
    reply_len = strcmp(*(char **)(p_case_item + item_idx * k_autotest_case_stride + k_autotest_item_key_off),*(char **)(p_case_item + next_idx * k_autotest_case_stride + k_autotest_item_key_off));
    reply_status = 3;
    if (reply_len != 0) goto LAB_00445478;
  }
  p_case_item = p_case_item + next_idx * k_autotest_case_stride;
  name_len = 0;
  if (*(char **)(p_case_item + k_autotest_item_name_off) != (char *)0x0) {
    name_len = strlen(*(char **)(p_case_item + k_autotest_item_name_off));
    name_len = name_len & k_autotest_byte_mask;
  }
  if (*(char **)(p_case_item + k_autotest_item_aux_off) == (char *)0x0) {
    aux_str_len = 0;
  }
  else {
    aux_str_len = strlen(*(char **)(p_case_item + k_autotest_item_aux_off));
    aux_str_len = aux_str_len & k_autotest_byte_mask;
  }
  reply_buf[1] = *(byte *)(p_case_item + k_autotest_item_type_off);
  reply_buf[3] = *(undefined1 *)(p_case_item + k_autotest_item_flag_off);
  reply_buf[2] = (byte)name_len;
  reply_desc_len = (undefined1)aux_str_len;
  bound_hi_word1 = *(undefined4 *)(p_case_item + k_autotest_item_high_off + 4);
  bound_hi_word0 = *(undefined4 *)(p_case_item + k_autotest_item_high_off);
  bound_hi_wide = *(undefined8 *)(p_case_item + k_autotest_item_high_off);
  /* Encode the low/high bounds into reply_buf; cfg_hdr doubles as value scratch. */
  switch((uint)reply_buf[1]) {
  case 0:
  case 10:
    reply_val_b0 = __fixunsdfsi();
    reply_val_b1 = __fixunsdfsi(bound_hi_word0,bound_hi_word1);
    goto LAB_004455f8;
  case 1:
    bound_lo_word = __fixunsdfsi();
    bound_lo_conv._0_4_ = CONCAT22(bound_lo_word,bound_lo_conv._2_2_);
    bound_hi_word = __fixunsdfsi(bound_hi_word0,bound_hi_word1);
    goto LAB_0044562c;
  case 2:
    bound_lo_conv._0_4_ = __fixunsdfsi();
    cfg_hdr._0_4_ = __fixunsdfsi(bound_hi_word0,bound_hi_word1);
    goto LAB_00445664;
  case 3:
    bound_lo_conv = __fixunsdfdi();
    bound_hi_wide = __fixunsdfdi(bound_hi_word0,bound_hi_word1);
    break;
  case 4:
    reply_val_b0 = __fixdfsi();
    reply_val_b1 = __fixdfsi(bound_hi_word0,bound_hi_word1);
LAB_004455f8:
    reply_len = k_autotest_case_pair_len_u8;
LAB_0044575c:
    reply_len = reply_len + k_autotest_case_reply_hdr_len;
    goto LAB_00445760;
  case 5:
    bound_lo_word = __fixdfsi();
    bound_lo_conv._0_4_ = CONCAT22(bound_lo_word,bound_lo_conv._2_2_);
    bound_hi_word = __fixdfsi(bound_hi_word0,bound_hi_word1);
LAB_0044562c:
    reply_val_b0 = (undefined1)((ushort)bound_lo_word >> 8);
    reply_val_b1 = (undefined1)bound_lo_word;
    cfg_hdr._0_4_ = CONCAT22(bound_hi_word,cfg_hdr._2_2_);
    reply_val_b2 = (undefined1)((ushort)bound_hi_word >> 8);
    reply_val_b3 = (undefined1)bound_hi_word;
    reply_len = k_autotest_case_pair_len_u16;
    goto LAB_0044575c;
  case 6:
    bound_lo_conv._0_4_ = __fixdfsi();
    cfg_hdr._0_4_ = __fixdfsi(bound_hi_word0,bound_hi_word1);
LAB_00445664:
    memcpy(&reply_val_b0,&bound_lo_conv,4);
    memcpy(reply_val_b4_7,&cfg_hdr,4);
    reply_len = k_autotest_case_pair_len_u32;
    goto LAB_00445760;
  case 7:
    bound_lo_conv = __fixdfdi();
    bound_hi_wide = __fixdfdi(bound_hi_word0,bound_hi_word1);
    break;
  case 8:
    reply_len = reply_buf[1] + k_autotest_case_reply_hdr_len;
    bound_lo_conv._0_4_ = __truncdfsf2();
    cfg_hdr._0_4_ = __truncdfsf2(bound_hi_word0,bound_hi_word1);
    memcpy(&reply_val_b0,&bound_lo_conv,4);
    memcpy(reply_val_b4_7,&cfg_hdr,4);
    goto LAB_00445760;
  case 9:
    bound_lo_conv = *(undefined8 *)(p_case_item + k_autotest_item_low_off);
    break;
  default:
    reply_len = 0;
    goto LAB_0044575c;
  }
  cfg_hdr = bound_hi_wide;
  memcpy(&reply_val_b0,&bound_lo_conv,8);
  memcpy(reply_val_b8_on,&cfg_hdr,8);
  reply_len = k_autotest_case_pair_len_u64;
LAB_00445760:
  if (name_len != 0) {
    p_copy_dst = reply_buf + reply_len;
    reply_len = reply_len + name_len;
    memcpy(p_copy_dst,*(void **)(p_case_item + k_autotest_item_name_off),name_len);
  }
  if (aux_str_len != 0) {
    p_copy_dst = reply_buf + reply_len;
    reply_len = reply_len + aux_str_len;
    memcpy(p_copy_dst,*(void **)(p_case_item + k_autotest_item_aux_off),aux_str_len);
  }
LAB_00445480:
  protocol_sendcfg_receiver
            (&cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(&cfg_hdr,k_proto_cmd_autotest_case_item,reply_buf,reply_len);
  return;
}



/* ===== UNIT END 00445348_req_get_case_item_info ===== */
/* ===== UNIT BEGIN 004457a4_req_get_obse_item_info BYTES=3088 SHA256=da21ac301b7b8a96fcefc6785495b395295dd06cf69ca41c49bd1d7c8c890596 ===== */
/* 004457a4 req_get_obse_item_info */

#define k_autotest_obse_reply_size 0x67 /* reply buffer bytes */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_proto_cmd_autotest_obse_item 0xe2 /* protocol cmd: observable item info */
#define k_autotest_stride16 0x10 /* module status / observable entry stride */
#define k_autotest_req_obse_idx_off 0x11 /* request field: observable index */
#define k_autotest_req_obse_delta_off 0x13 /* request field: observable delta */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_obse_item_info(undefined4 proto_ctx,int request)

{
  uint item_idx;
  size_t name_len;
  uint module_idx;
  int p_item;
  char *name_str;
  uint next_idx;
  int reply_len;
  unsigned char __pad16[16]; unsigned char __frame[242];
#define reply_status (*( char * )( __frame + 0 ))
#define item_type (*( undefined1 * )( __frame + 1 ))
#define name_len_byte (*( undefined1 * )( __frame + 2 ))

  undefined1 name_buf [101];
  undefined1 cfg_hdr [28];
  
  /* Validate the requested observable and return its type byte plus name. */
  memset(&reply_status,0,k_autotest_obse_reply_size);
  item_idx = (uint)*(ushort *)(request + k_autotest_req_obse_idx_off);
  module_idx = (uint)*(ushort *)(request + 0xf);
  next_idx = *(ushort *)(request + k_autotest_req_obse_delta_off) + item_idx & k_autotest_u16_mask;
  if ((module_idx < k_autotest_module_count) && ((&g_autotest_module_status_tab)[module_idx * k_autotest_stride16] == '\x01')) {
    reply_len = (&g_autotest_module_info_tab)[module_idx * 4];
    p_item = *(int_u *)(reply_len + 8);
    if ((item_idx < *(ushort *)(reply_len + 0x16)) &&
       (((int)(uint)*(byte *)(*(int_u *)(reply_len + k_autotest_stride16) + (uint)(*(ushort *)(request + k_autotest_req_obse_idx_off) >> 3)) >>
         (item_idx & 7) & 1U) != 0)) {
      if ((*(ushort *)(reply_len + 0x16) <= next_idx) ||
         ((*(ushort *)(request + k_autotest_req_obse_delta_off) != 0 &&
          (reply_len = strcmp(*(char **)(p_item + item_idx * k_autotest_stride16 + 4),*(char **)(p_item + next_idx * k_autotest_stride16 + 4))
          , reply_len != 0)))) {
        reply_status = '\x03';
      }
    }
    else {
      reply_status = '\x02';
    }
  }
  else {
    reply_status = '\x01';
    p_item = 0;
  }
  reply_len = 1;
  if (reply_status == '\0') {
    p_item = p_item + next_idx * k_autotest_stride16;
    item_type = *(undefined1 *)(p_item + 0xc);
    name_str = *(char **)(p_item + 8);
    name_len = strlen(name_str);
    name_len_byte = (undefined1)name_len;
    reply_len = (name_len & 0xff) + 3;
    memcpy(name_buf,name_str,name_len & 0xff);
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_obse_item,&reply_status,reply_len);
  return;
}



/* ===== UNIT END 004457a4_req_get_obse_item_info ===== */
/* ===== UNIT BEGIN 00445954_send_autotest_observables BYTES=5783 SHA256=0abcb7ac6dbdabfc41ed666433a669108842be245612973506b6da28cff6553e ===== */
/* 00445954 send_autotest_observables */

/* WARNING: Removing unreachable block (ram,0x00445a30) */

#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_status_stride 0x10 /* status/frequency table index stride */
#define k_autotest_obs_cnt_stride 8 /* observable count table index stride */
#define k_autotest_last_send_stride 4 /* last-send timestamp table index stride */
#define k_autotest_module_info_stride 4 /* module info table index stride */
#define k_autotest_obs_payload_max 0x126 /* observable payload bytes */
#define k_autotest_obs_payload_size 300 /* payload buffer bytes incl. header */
#define k_autotest_reply_hdr_len 6 /* module index + timestamp header bytes */
#define k_autotest_tick_ms 0x14 /* timestamp unit (ms per tick) */
#define k_autotest_ms_per_sec 1000 /* milliseconds per second */
#define k_autotest_type_string 10 /* string observable type id */
#define k_autotest_item_str_len_off 0xe /* observable entry: string length field */
#define k_autotest_byte_mask 0xff /* byte truncation mask */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_ctx_type_shift 0x15 /* receiver ctx: module type bit offset */
#define k_autotest_ctx_type_mask 7 /* receiver ctx: module type mask */
#define k_autotest_ctx_attr_shift 0x10 /* receiver ctx: module attr bit offset */
#define k_autotest_ctx_attr_mask 0x1f /* receiver ctx: module attr mask */
#define k_proto_cmd_autotest_observables 0xe0 /* protocol cmd: observable values */

void send_autotest_observables(void)

{
  short obs_count;
  int now_ms;
  undefined4 stamp_ms;
  uint value_len;
  void *copy_dst;
  uint type_or_len;
  int work_i;
  uint remaining;
  undefined4 *p_observable;
  uint module_idx;
  short obs_idx;
  undefined1 *p_out;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define payload_module_idx (*( undefined2 * )( __frame + 0 ))
#define payload_time_lo (*( undefined2 * )( __frame + 2 ))
#define payload_time_hi (*( undefined2 * )( __frame + 4 ))
#define time_ticks (*( undefined4 * )( __frame + 324 ))
#define copy_len (*( uint * )( __frame + 328 ))

  undefined1 payload_buf [294];
  undefined1 cfg_hdr [24];

  module_idx = 0;
  if (g_autotest_mode != 0) {
    for (; module_idx < k_autotest_module_count; module_idx = module_idx + 1 & k_autotest_u16_mask) {
      work_i = module_idx * k_autotest_status_stride;
      if ((((&g_autotest_module_status_tab)[work_i] == '\x01') && ((&g_autotest_module_obs_cnt_tab)[module_idx * k_autotest_obs_cnt_stride] != 0)) &&
         ((&g_autotest_module_obs_freq_tab)[work_i] != '\0')) {
        now_ms = autotest_port_get_systime_ms();
        if ((byte)(&g_autotest_module_obs_freq_tab)[work_i] == 0) {
          trap(0x1c00);
        }
        if (k_autotest_ms_per_sec / (byte)(&g_autotest_module_obs_freq_tab)[work_i] < (uint)(now_ms - (&g_autotest_module_last_send_ms_tab)[module_idx * k_autotest_last_send_stride])) {
          /* Timestamp tag is stored in 20 ms units in the payload header. */
  time_ticks = autotest_port_get_systime_ms();
          time_ticks = time_ticks / k_autotest_tick_ms;
          p_out = payload_buf;
          memset(&payload_module_idx,0,k_autotest_obs_payload_size);
          p_observable = *(undefined4 **)((&g_autotest_module_info_tab)[module_idx * k_autotest_module_info_stride] + 8);
          obs_count = *(short_u *)((&g_autotest_module_info_tab)[module_idx * k_autotest_module_info_stride] + 0x16);
          stamp_ms = autotest_port_get_systime_ms();
          (&g_autotest_module_last_send_ms_tab)[module_idx * k_autotest_last_send_stride] = stamp_ms;
          payload_module_idx = (undefined2)module_idx;
          payload_time_lo = time_ticks._0_2_;
          remaining = k_autotest_obs_payload_max;
          payload_time_hi = time_ticks._2_2_;
          /* Pack observable values: strings as len+bytes, others by type width. */
          for (obs_idx = 0; obs_idx != obs_count; obs_idx = obs_idx + 1) {
            type_or_len = (uint)*(byte *)(p_observable + 3);
            if (type_or_len == k_autotest_type_string) {
              type_or_len = (uint)*(ushort *)((int)p_observable + k_autotest_item_str_len_off);
              if (type_or_len == 0) {
                type_or_len = strlen((char *)*p_observable);
              }
              value_len = type_or_len & k_autotest_byte_mask;
              if (remaining < value_len + 1) goto LAB_00445b90;
              *p_out = (char)type_or_len;
              remaining = (remaining - 1) - value_len;
              copy_len = value_len;
              copy_dst = memcpy(p_out + 1,(void *)*p_observable,value_len);
              p_out = (undefined1 *)((int)copy_dst + copy_len);
            }
            else {
              value_len = 0;
              if ((type_or_len < k_autotest_type_string) &&
                 (value_len = (uint)*(byte *)((int)&k_autotest_observable_type_len_table + type_or_len), remaining < value_len))
              goto LAB_00445b90;
              remaining = remaining - value_len;
              work_i = autotest_value_copy(p_out,*p_observable);
              p_out = p_out + work_i;
            }
            remaining = remaining & k_autotest_u16_mask;
            p_observable = p_observable + 4;
          }
          protocol_sendcfg_receiver
                    (cfg_hdr,g_autotest_receiver_ctx._0_1_,g_autotest_receiver_ctx >> k_autotest_ctx_type_shift & k_autotest_ctx_type_mask,
                     g_autotest_receiver_ctx >> k_autotest_ctx_attr_shift & k_autotest_ctx_attr_mask);
          protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_observables,&payload_module_idx,(k_autotest_obs_payload_max - remaining & k_autotest_u16_mask) + k_autotest_reply_hdr_len);
        }
      }
LAB_00445b90:
    }
  }
  return;
}



/* ===== UNIT END 00445954_send_autotest_observables ===== */
/* ===== UNIT BEGIN 004460c0_autotest_port_get_systime_ms BYTES=480 SHA256=58cf5ce72f4647223485d8314ad2db01720a4bb7afa94e0374576a353093f746 ===== */
/* 004460c0 autotest_port_get_systime_ms */

#define k_msec_per_sec 1000 /* milliseconds per second; also microseconds per millisecond */
#define k_clock_monotonic 1 /* CLOCK_MONOTONIC */

/* WARNING: Removing unreachable block (ram,0x0044115c) */

int autotest_port_get_systime_ms(void)

{
  int sec;
  int usec;
  
  /* Millisecond timestamp built from the monotonic clock. */
  get_systemtime(k_clock_monotonic,&sec);
  return sec * k_msec_per_sec + usec / k_msec_per_sec;
}



/* ===== UNIT END 004460c0_autotest_port_get_systime_ms ===== */
