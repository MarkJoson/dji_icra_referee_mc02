/* Cluster: armor_ir
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 004149d8_FUN_004149d8 BYTES=5342 SHA256=912fcc8ffe0201559b2e6aa56c19ab5a5b9d4b6bc25ab1d205e374f5bc24fe2d ===== */
/* 004149d8 armor_hit_forward_handle (was FUN_004149d8) */
/* file-local armor-hit constants */
#define k_slot_index_mask 0x1f /* payload slot index mask */
#define k_armor_history_stride 0x6c /* bytes per armor record in g_armor_hit_history */
#define k_armor_history_word_stride 0x36 /* 16-bit words per armor record */
#define k_armor_history_samples 0x32 /* samples stored per armor record */
#define k_armor_history_bytes 100 /* byte span of the stored sample list */
#define k_armor_history_last 0x31 /* last valid sample index */
#define k_armor_hit_payload_len 0x10 /* forwarded 0x25 payload bytes */
#define k_cmd_armor_hit_0x25 0x25 /* server command id for armor hits */
#define k_hit_report_interval_ms 500 /* sendcfg attribute interval */
#define k_armor_hit_light_ms 300 /* hit light-effect timer period */
#define k_light_bit_armor_hit_42 0x200000 /* 42mm hit light-effect bit */
#define k_light_bit_armor_hit_17 0x100000 /* 17mm hit light-effect bit */
#define k_usec_per_sec 1000000 /* microseconds per second for the timestamp conversion */

void armor_hit_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp) __asm__("FUN_004149d8");
void armor_hit_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp)

{
  longlong timestamp_us64;
  undefined4 float_word;
  byte armor_type;
  uint scratch_u32;
  int hist_offset;
  char *p_armor_history;
  int history_entry_index;
  uint timestamp_low;
  char *p_sample;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define hit_pkt_word0 (*( uint * )( __frame + 0 ))
#define hit_pkt_word4 (*( undefined4 * )( __frame + 4 ))
#define hit_ts_sec_be (*( uint * )( __frame + 8 ))
#define hit_ts_usec_be (*( uint * )( __frame + 12 ))

  scratch_u32 = *(byte *)(payload + 9) & k_slot_index_mask;
  if (scratch_u32 < 10) {
    p_armor_history = &g_armor_hit_history + scratch_u32 * k_armor_history_stride;
    if (*p_armor_history == '\0') {
      *p_armor_history = '\x01';
      hist_offset = 0;
      do {
        history_entry_index = (*(byte *)(payload + 9) & k_slot_index_mask) * k_armor_history_word_stride + hist_offset;
        hist_offset = hist_offset + 1;
        *(undefined2 *)(&g_armor_hit_history + (history_entry_index + 4) * 2) = *(undefined2 *)(payload + 10);
      } while (hist_offset != k_armor_history_samples);
    }
    else {
      hist_offset = 0;
      p_sample = p_armor_history;
      do {
        hist_offset = hist_offset + 2;
        if (*(short_u *)(p_sample + 8) == *(short_u *)(payload + 10)) {
          return;
        }
        p_sample = p_armor_history + hist_offset;
      } while (hist_offset != k_armor_history_bytes);
      *(short_u *)(&g_armor_hit_history + (scratch_u32 * k_armor_history_word_stride + *(int_u *)(&g_armor_hit_history_index + scratch_u32 * k_armor_history_stride) + 4) * 2) =
           *(short_u *)(payload + 10);
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_armor_history_stride;
      *(int_u *)(&g_armor_hit_history_index + hist_offset) = *(int_u *)(&g_armor_hit_history_index + hist_offset) + 1;
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_armor_history_stride;
      if (k_armor_history_last < *(uint *)(&g_armor_hit_history_index + hist_offset)) {
        *(undefined4 *)(&g_armor_hit_history_index + hist_offset) = 0;
      }
    }
  }
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0xf));
  *(undefined4 *)(payload + 0xf) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x13));
  *(undefined4 *)(payload + 0x13) = float_word;
  hit_pkt_word0 = CONCAT13(*(undefined1 *)(payload + 0x17),
                      (int3)CONCAT31(hit_pkt_word0._0_3_,*(undefined1 *)(payload + 9))) & 0x3ffff1f;
  scratch_u32 = __fixunssfsi(float_word);
  hit_pkt_word0 = hit_pkt_word0 & 0xff0000ff | (scratch_u32 & 0xffff) << 8;
  hit_pkt_word4 = *(undefined4 *)(payload + 0xf);
  if (timestamp == (int_u *)0x0) {
    hit_ts_usec_be = 0;
    hit_ts_sec_be = 0;
  }
  else {
    timestamp_us64 = (longlong)*timestamp * k_usec_per_sec + (longlong)timestamp[1];
    timestamp_low = (uint)timestamp_us64;
    scratch_u32 = (uint)((ulonglong)timestamp_us64 >> 0x20);
    hit_ts_sec_be = timestamp_low * 0x1000000 | timestamp_low >> 0x18 | (timestamp_low & 0xff0000) >> 8 | (timestamp_low & 0xff00) << 8;
    hit_ts_usec_be = scratch_u32 * 0x1000000 | scratch_u32 >> 0x18 | (scratch_u32 & 0xff0000) >> 8 | (scratch_u32 & 0xff00) << 8;
  }
  hit_pkt_word4 = HOST_ENDIAN_FLOAT(hit_pkt_word4);
  hit_pkt_word0 = hit_pkt_word0 & 0xff0000ff |
             ((hit_pkt_word0 >> 8 & 0xffff) >> 8 | (hit_pkt_word0 >> 8 & 0xff) << 8) << 8;
  protocol_send_server(2,k_hit_report_interval_ms,1,0,k_cmd_armor_hit_0x25,&hit_pkt_word0,k_armor_hit_payload_len);
  armor_type = *(byte *)(payload + 0x17) & 3;
  if (armor_type == 2) {
    GameState_SetLightEffectBits(k_light_bit_armor_hit_42);
    stimer_set_period_ms(g_game_attacked_42mm_timer,k_armor_hit_light_ms);
    float_word = g_game_attacked_42mm_timer;
  }
  else {
    if (armor_type != 1) {
      return;
    }
    GameState_SetLightEffectBits(k_light_bit_armor_hit_17);
    stimer_set_period_ms(g_game_attacked_17mm_timer,k_armor_hit_light_ms);
    float_word = g_game_attacked_17mm_timer;
  }
  stimer_reset(float_word);
  return;
}



/* ===== UNIT END 004149d8_FUN_004149d8 ===== */
/* ===== UNIT BEGIN 00427b7c_FUN_00427b7c BYTES=2323 SHA256=d31ad3eedf0284c75a52cb06c1c74303cbcf3333641d5ee5719d7bdc5abda933 ===== */
/* 00427b7c ir_cmd_cb (was FUN_00427b7c) */
void ir_cmd_cb(undefined4 unused_ctx,undefined4 *ir_event) __asm__("FUN_00427b7c");
void ir_cmd_cb(undefined4 unused_ctx,undefined4 *ir_event)

{
  /* wave 2: ir_event->key code selects the action; target_work_mode feeds prepare_work_mode. */
  int area_or_mode;
  undefined4 target_work_mode;
  
  light_manager_ir_recv_handler();
  switch(*ir_event) {
  case 1:
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    target_work_mode = 1;
    goto LAB_00427c0c;
  case 2:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 2;
    if (area_or_mode != 2) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(2);
    target_work_mode = 2;
    break;
  case 3:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 3;
    if (area_or_mode != 3) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(3);
    target_work_mode = 3;
    break;
  case 4:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 4;
    if (area_or_mode != 4) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(4);
    target_work_mode = 4;
    break;
  case 5:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 5;
    if (area_or_mode != 5) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(5);
    target_work_mode = 5;
    break;
  case 6:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 7;
    if (area_or_mode != 7) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(7);
    target_work_mode = 7;
    break;
  case 7:
    enter_offline_mode();
    return;
  case 8:
    target_work_mode = 0;
    goto LAB_00427d4c;
  case 9:
    target_work_mode = GameState_GetMaxHP();
LAB_00427d4c:
    GameState_SetCurHP(target_work_mode);
    return;
  case 10:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 6;
    if (area_or_mode != 6) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(6);
    target_work_mode = 6;
    break;
  case 0xb:
    developer_option_cmd(1);
    return;
  default:
    goto switchD_00427bbc_default;
  }
  if (area_or_mode != 1) {
switchD_00427bbc_default:
    return;
  }
LAB_00427c0c:
  prepare_work_mode(target_work_mode);
  return;
}



/* ===== UNIT END 00427b7c_FUN_00427b7c ===== */
/* ===== UNIT BEGIN 0042de30_FUN_0042de30 BYTES=923 SHA256=17197ac910a5e29844e68d651fa2209c217ac488eac7347cc941e9eb9e9bd949 ===== */
/* 0042de30 armor_send_cfg (was FUN_0042de30) */
#define k_armor_cfg_block_len 0xc
#define k_armor_cmd_send_cfg 0x1017
void armor_send_cfg(uint cfg_word) __asm__("FUN_0042de30");
void armor_send_cfg(uint cfg_word)

{
  /* cfg_word packs the armor cfg index (bits 16-20), receiver id (bits 21-23)
     and module id (bits 24+); armor_cfg_base is the 12-byte-per-entry table. */
  int armor_cfg_base;
  uint cfg_index;
  undefined1 receiver_id;
  undefined1 cfg [28];
  
  cfg_index = cfg_word >> 0x10 & 0x1f;
  armor_cfg_base = RobotCfgTab_GetArmorCfg();
  if (cfg_index < 0xb) {
    receiver_id = (undefined1)(cfg_word >> 0x18);
    protocol_sendcfg_receiver(cfg,receiver_id,cfg_word >> 0x15 & 7,cfg_index);
    protocol_sendcfg_version(cfg,1);
    protocol_sendcfg_attr(cfg,2,500,1,0);
    protocol_send(cfg,k_armor_cmd_send_cfg,armor_cfg_base + cfg_index * k_armor_cfg_block_len,k_armor_cfg_block_len);
  }
  return;
}



/* ===== UNIT END 0042de30_FUN_0042de30 ===== */
/* ===== UNIT BEGIN 0042ded4_FUN_0042ded4 BYTES=227 SHA256=8323132393358b12f3baaad7e66895758d380ab2c533e13fe5396fbecf62cb16 ===== */
/* 0042ded4 armor_save_cpuid (was FUN_0042ded4) */
void armor_save_cpuid(void) __asm__("FUN_0042ded4");
void armor_save_cpuid(void)

{
  file_write("/etc/robomaster/config/armor_cpuid",&g_armor_cpuid_cnt,0x8e,0);
  return;
}



/* ===== UNIT END 0042ded4_FUN_0042ded4 ===== */
/* ===== UNIT BEGIN 0042def0_FUN_0042def0 BYTES=498 SHA256=79260bb7f36489a9e2987d77bb246aac1df65d3921b9bec60233cc6e37727eae ===== */
/* 0042def0 armor_cpuid_to_hex (was FUN_0042def0) */
void armor_cpuid_to_hex(int hex_out,int cpuid_bytes) __asm__("FUN_0042def0");
void armor_cpuid_to_hex(int hex_out,int cpuid_bytes)

{
  int sprintf_ret;
  int byte_idx;
  uint out_off;
  
  byte_idx = 0;
  out_off = 0;
  do {
    sprintf_ret = sprintf((char *)(hex_out + out_off),"%x",(uint)*(byte *)(cpuid_bytes + byte_idx));
    byte_idx = byte_idx + 1;
    out_off = out_off + sprintf_ret & 0xffff;
  } while (byte_idx != 0xc);
  return;
}



/* ===== UNIT END 0042def0_FUN_0042def0 ===== */
/* ===== UNIT BEGIN 0042df74_FUN_0042df74 BYTES=271 SHA256=e3ab50f3ed8f3fb9bd0b6d39c0cd00e00009bf9f2f92fca09befdaded2e8ead6 ===== */
/* 0042df74 armor_cpuid_format_scratch (was FUN_0042df74) */
void armor_cpuid_format_scratch(undefined4 cpuid) __asm__("FUN_0042df74");
void armor_cpuid_format_scratch(undefined4 cpuid)

{
  undefined1 hex_buf [132];
  
  armor_cpuid_to_hex(hex_buf,cpuid);
  return;
}



/* ===== UNIT END 0042df74_FUN_0042df74 ===== */
/* ===== UNIT BEGIN 0042df98_armor_acq_id BYTES=2814 SHA256=66c36a1e260a1ece8f67c6eef307c9bc3be9dcf36858b827d93a12c3a4356375 ===== */
/* 0042df98 armor_acq_id */
#define k_armor_cpuid_entry_size 0xe
#define k_armor_cpuid_len 0xc

void armor_acq_id(undefined4 unused,int pkt)

{
  byte cpuid_len;
  bool is_new;
  undefined **p_next;
  uint hdr_word;
  int memcmp_ret;
  uint work_u;
  undefined4 *new_node;
  ushort module_id;
  undefined **p_node;
  uint hdr_be;
  undefined **p_prev;
  uint acq_cnt;
  undefined *p_acq_entry;
  undefined1 crc_input [8];
  undefined1 pkt_body [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
/* crc_rx is the CRC byte carried by the packet; crc_input is
   the stored cpuid followed by the new bytes over which the CRC is checked. */
#define crc_rx (*( byte * )( __frame + 0 ))
  hdr_word = *(uint *)(pkt + 0x13);
  cpuid_len = *(byte *)(pkt + 0x17);
  hdr_be = hdr_word << 0x18 | (hdr_word & 0xff00) << 8;
  is_new = true;
  p_next = *(undefined ***)p_armor_mon_list;
  p_prev = (undefined **)p_armor_mon_list;
  do {
    p_node = p_next;
    module_id = (ushort)(hdr_be >> 0x12);
    if (p_prev == &p_armor_mon_list) {
      if ((is_new) && (new_node = (undefined4 *)heap_malloc(0x18), new_node != (undefined4 *)0x0)) {
        memcpy(new_node + 2,(void *)(pkt + 0x18),8);
        *(ushort *)(new_node + 5) = module_id;
        *(undefined4 **)(p_armor_mon_list + 4) = new_node;
        *new_node = p_armor_mon_list;
        new_node[1] = &p_armor_mon_list;
        p_armor_mon_list = (undefined *)new_node;
      }
      return;
    }
    if ((uint)*(ushort *)(p_prev + 5) == hdr_be >> 0x12) {
      if (hdr_word >> 0x18 == 0) {
        memcmp_ret = memcmp((void *)(pkt + 0x18),p_prev + 2,(uint)cpuid_len);
        is_new = (bool)(is_new & memcmp_ret != 0);
      }
      else if (hdr_word >> 0x18 == 1) {
        memcpy(crc_input,p_prev + 2,8);
        memcpy(pkt_body,(void *)(pkt + 0x18),(uint)cpuid_len);
        work_u = get_crc8(crc_input,k_armor_cpuid_len,0x77);
        is_new = false;
        if (crc_rx == work_u) {
          acq_cnt = (uint)g_armor_cpuid_acq_cnt;
          p_acq_entry = &g_armor_cpuid_acq_tab;
          for (work_u = 0; (int)work_u < (int)acq_cnt; work_u = work_u + 1) {
            memcmp_ret = memcmp(p_acq_entry,crc_input,k_armor_cpuid_len);
            p_acq_entry = p_acq_entry + k_armor_cpuid_entry_size;
            if (memcmp_ret == 0) {
              return;
            }
          }
          is_new = false;
          if ((work_u == acq_cnt) && (work_u < 10)) {
            memcpy(&g_armor_cpuid_acq_tab + work_u * k_armor_cpuid_entry_size,crc_input,k_armor_cpuid_len);
            g_armor_cpuid_acq_cnt = (char)work_u + 1;
            (&g_armor_cpuid_acq_id_tab)[work_u * 7] = module_id;
            armor_cpuid_format_scratch(crc_input);
          }
        }
      }
    }
    p_next = (undefined **)*p_node;
    p_prev = p_node;
  } while( true );
}



/* ===== UNIT END 0042df98_armor_acq_id ===== */
/* ===== UNIT BEGIN 0042e1a8_armor_get_cpuid_handler BYTES=1052 SHA256=b789ad5062debbf89767f8af5f40c7a9fc4392c1f49bcb0cd30b09afdafcc6e4 ===== */
/* 0042e1a8 armor_get_cpuid_handler */
#define k_armor_cpuid_id_base 0x240
#define k_armor_cpuid_entry_size 0xe
#define k_armor_cpuid_len 0xc

void armor_get_cpuid_handler(undefined4 unused,int pkt)

{
  bool scan_more;
  uint cpuid_cnt;
  uint scan_idx;
  short_u *p_id_entry;
  short cpuid_id;
  
  cpuid_cnt = (uint)g_armor_cpuid_cnt;
  if (cpuid_cnt < 0xb) {
    cpuid_id = (*(byte *)(pkt + 9) & 0x1f) + k_armor_cpuid_id_base;
    scan_idx = 0;
    scan_more = cpuid_cnt != 0;
    p_id_entry = &g_armor_cpuid_id_tab;
    while (scan_more) {
      scan_idx = scan_idx + 1;
      if (*p_id_entry == cpuid_id) {
        return;
      }
      scan_more = scan_idx < cpuid_cnt;
      p_id_entry = p_id_entry + 7;
    }
    (&g_armor_cpuid_id_tab)[cpuid_cnt * 7] = cpuid_id;
    memcpy(&g_armor_cpuid_tab + cpuid_cnt * k_armor_cpuid_entry_size,(void *)(pkt + 0xf),k_armor_cpuid_len);
    armor_cpuid_format_scratch(&g_armor_cpuid_tab + (uint)g_armor_cpuid_cnt * k_armor_cpuid_entry_size);
    g_armor_cpuid_cnt = g_armor_cpuid_cnt + 1;
  }
  return;
}



/* ===== UNIT END 0042e1a8_armor_get_cpuid_handler ===== */
/* ===== UNIT BEGIN 0042e270_armor_reset_cfg BYTES=455 SHA256=88eac33dd815b9d65df4e814c5f111fb44f50fb53c549d67e422035e9d55487c ===== */
/* 0042e270 armor_reset_cfg */
#define k_armor_cmd_reset_cfg 0x1018

void armor_reset_cfg(void)

{
  undefined1 cfg [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define reset_payload (*( undefined1 (*)[12] )( __frame + 0 ))
  reset_payload[0] = 0;
  protocol_sendcfg_receiver(cfg,2,7,0x1f);
  protocol_sendcfg_version(cfg,1);
  protocol_sendcfg_attr(cfg,1,0,0,0);
  protocol_send(cfg,k_armor_cmd_reset_cfg,reset_payload,1);
  return;
}



/* ===== UNIT END 0042e270_armor_reset_cfg ===== */
/* ===== UNIT BEGIN 0042e2d8_armor_get_cfg_handler BYTES=460 SHA256=2afa426cbbe7746b2c24cab8d3cccdfe3ca002d0d376e5b1884af13119f9ea47 ===== */
/* 0042e2d8 armor_get_cfg_handler */

void armor_get_cfg_handler(undefined4 unused,int pkt)

{
  int armor_cfg_base;
  uint cfg_index;
  
  cfg_index = *(byte *)(pkt + 9) & 0x1f;
  armor_cfg_base = RobotCfgTab_GetArmorCfg();
  if ((cfg_index < 10) &&
     (armor_cfg_base = memcmp((void *)(armor_cfg_base + cfg_index * 0xc),(void *)(pkt + 0xf),0xc), armor_cfg_base != 0)) {
    armor_send_cfg((uint)*(ushort *)(pkt + 8) << 0x10);
    return;
  }
  return;
}



/* ===== UNIT END 0042e2d8_armor_get_cfg_handler ===== */
/* ===== UNIT BEGIN 0042e360_armor_req_cfg_handler BYTES=163 SHA256=562f7d691d1d09b7f4debf9e3c3477c95e23e3e4ecf29f51338e968ee784757a ===== */
/* 0042e360 armor_req_cfg_handler */

void armor_req_cfg_handler(undefined4 unused,int pkt)

{
  armor_send_cfg((uint)*(ushort *)(pkt + 8) << 0x10);
  return;
}



/* ===== UNIT END 0042e360_armor_req_cfg_handler ===== */
/* ===== UNIT BEGIN 0042e398_armor_loop_handler BYTES=7727 SHA256=511a3e4a3777aef29c7977138d8b744143a7e3161c4cc77ceb4562f8c02d6b6f ===== */
/* 0042e398 armor_loop_handler */
#define k_armor_cmd_cpuid_report 0x1011
#define k_armor_cmd_cpuid_req 0x1010
#define k_armor_cmd_autoid_req 0x1005
#define k_armor_cpuid_tab_size 0x8e
#define k_armor_cpuid_id_base 0x240
#define k_armor_cpuid_entry_size 0xe
#define k_armor_cpuid_len 0xc

void armor_loop_handler(void)

{
  byte module_num_lo;
  byte module_num_hi;
  bool loop_more;
  undefined4 *p_prev;
  byte *p_module_num;
  uint work_u;
  int work_i;
  undefined *work_ptr;
  undefined **p_node;
  undefined **p_next;
  char offline_cnt;
  int id_offset;
  uint module_idx;
  undefined *work_ptr2;
  ushort *p_id_entry;
  uint module_id;
  undefined *p_acq_entry;
  undefined *acq_idx;
  uint scan_val;
  undefined1 cfg [100];
  unsigned char __pad16[16]; unsigned char __frame[4153];
/* receiver_cfg is the 24-byte sendcfg receiver/payload head; reply_module_id
   is the module id byte prefixed to the cpuid reply; offline_slots collects
   the indexes of modules that failed the online check. */
#define receiver_cfg (*( byte (*)[24] )( __frame + 0 ))
#define reply_module_id (*( char * )( __frame + 24 ))
#define offline_slots (*( byte (*)[4] )( __frame + 40 ))

  undefined1 cpuid_bytes [15];

  undefined *saved_ptr;
  
  switch(g_armor_autoid_state) {
  case 0:
    memset(&g_armor_cpuid_acq_cnt,0,k_armor_cpuid_tab_size);
    memset(&g_armor_cpuid_cnt,0,k_armor_cpuid_tab_size);
    file_read("/etc/robomaster/config/armor_cpuid",&g_armor_cpuid_cnt,k_armor_cpuid_tab_size,0);
    goto LAB_0042e564;
  case 1:
    memset(&g_armor_cpuid_cnt,0,k_armor_cpuid_tab_size);
    protocol_sendcfg_receiver(cfg,2,7,0x1f);
    protocol_sendcfg_attr(cfg,1,0,0,0);
    protocol_sendcfg_version(cfg,1);
    protocol_send(cfg,k_armor_cmd_cpuid_req,0,0);
    g_armor_autoid_deadline_ms = get_systemtime_ms(1);
    g_armor_autoid_state = 2;
    break;
  case 2:
    work_u = get_systemtime_ms(1);
    if (work_u <= g_armor_autoid_deadline_ms + 1000U) {
      return;
    }
    work_ptr = &g_armor_cpuid_tab;
    armor_save_cpuid();
    for (work_u = 0; work_u < g_armor_cpuid_cnt; work_u = work_u + 1) {
      armor_cpuid_format_scratch(work_ptr);
      work_ptr = work_ptr + k_armor_cpuid_entry_size;
    }
    p_node = (undefined **)p_armor_mon_list;
    p_next = *(undefined ***)p_armor_mon_list;
    while (p_node != &p_armor_mon_list) {
      p_prev = (undefined4 *)p_node[1];
      work_ptr = *p_node;
      *(undefined4 **)(work_ptr + 4) = p_prev;
      *p_prev = work_ptr;
      heap_free(p_node);
      p_node = p_next;
      p_next = (undefined **)*p_next;
    }
    memset(&g_armor_cpuid_acq_cnt,0,k_armor_cpuid_tab_size);
LAB_0042e564:
    g_armor_autoid_state = 3;
    break;
  case 3:
    module_idx = 0;
    p_module_num = (byte *)RobotCfgTab_GetModuleNum();
    scan_val = (*p_module_num & 0xf) + (uint)(*p_module_num >> 4);
    work_u = 0;
    while (module_idx < scan_val) {
      module_id = (module_idx & 0xff) + 1 & 0xff;
      work_i = module_state_errno_get(module_id);
      if ((work_i == 0) && (work_i = RobotState_ModuleIsOnLine(module_id), work_i != 0)) {
        module_idx = module_idx + 1;
      }
      else {
        if (work_u < 2) {
          offline_slots[work_u] = (byte)module_idx;
        }
        work_u = work_u + 1 & 0xff;
        module_idx = module_idx + 1;
      }
    }
    if (g_armor_cpuid_acq_cnt == '\0') {
      if (work_u != 1) {
        g_armor_autoid_pending = 0;
        return;
      }
      if (g_armor_autoid_pending == 0) {
        g_armor_autoid_pending = 1;
        return;
      }
      do {
        work_u = scan_val & 0xff;
        if (9 < scan_val) {
          work_u = 0;
          if (scan_val == 10) {
            return;
          }
          break;
        }
        work_i = RobotState_ModuleIsOnLine(work_u + 1 & 0xff);
        scan_val = scan_val + 1;
      } while (work_i == 0);
      receiver_cfg[0] = offline_slots[0];
      protocol_sendcfg_receiver(cfg,2,7,work_u);
      protocol_sendcfg_attr(cfg,1,0,0,0);
      protocol_sendcfg_version(cfg,1);
      protocol_send(cfg,k_armor_cmd_autoid_req,receiver_cfg,1);
      work_i = get_systemtime_ms(1);
      g_armor_autoid_deadline_ms = work_i + 5000;
    }
    else {
      if (g_armor_cpuid_acq_cnt != '\x02') {
        g_armor_autoid_pending = 0;
        return;
      }
      if (work_u != 2) {
        g_armor_autoid_pending = 0;
        return;
      }
      if (g_armor_autoid_pending == 0) {
        g_armor_autoid_pending = 1;
        return;
      }
      work_u = (uint)g_armor_cpuid_cnt;
      g_armor_autoid_pending = 0;
      p_acq_entry = &g_armor_cpuid_acq_tab;
      work_ptr = (undefined *)0x2;
      acq_idx = (undefined *)0x0;
      do {
        work_ptr2 = &g_armor_cpuid_tab;
        for (scan_val = 0; (int)scan_val < (int)work_u; scan_val = scan_val + 1) {
          saved_ptr = work_ptr;
          work_i = memcmp(p_acq_entry,work_ptr2,k_armor_cpuid_len);
          work_ptr2 = work_ptr2 + k_armor_cpuid_entry_size;
          work_ptr = saved_ptr;
          if (work_i == 0) break;
        }
        work_ptr2 = acq_idx + 1;
        if (scan_val == work_u) {
          work_i = (int)acq_idx << 1;
          work_ptr2 = acq_idx;
          goto LAB_0042e828;
        }
        p_acq_entry = p_acq_entry + k_armor_cpuid_entry_size;
        acq_idx = work_ptr2;
      } while (work_ptr2 != work_ptr);
      work_i = (int)work_ptr2 * 2;
LAB_0042e828:
      id_offset = (int)work_ptr2 * 0x10;
      work_u = *(ushort *)((int)&g_armor_cpuid_acq_id_tab + (id_offset - work_i)) - k_armor_cpuid_id_base;
      scan_val = offline_slots[0] + k_armor_cpuid_id_base;
      if (offline_slots[0] == work_u) {
        scan_val = 0;
      }
      if (offline_slots[1] != work_u) {
        scan_val = offline_slots[1] + k_armor_cpuid_id_base;
      }
      acq_idx = &g_armor_cpuid_acq_tab + (id_offset - work_i);
      armor_cpuid_format_scratch(acq_idx);
      p_id_entry = &g_armor_cpuid_id_tab;
      work_ptr = acq_idx;
      for (work_u = 0; work_u < g_armor_cpuid_cnt; work_u = work_u + 1) {
        if (*p_id_entry == scan_val) {
          saved_ptr = work_ptr;
          memcpy(p_id_entry + -6,work_ptr,k_armor_cpuid_len);
          work_ptr = saved_ptr;
        }
        p_id_entry = p_id_entry + 7;
      }
      armor_save_cpuid();
      reply_module_id = (char)scan_val + -0x40;
      memcpy(cpuid_bytes,&g_armor_cpuid_acq_tab + (id_offset - work_i),k_armor_cpuid_len);
      protocol_sendcfg_receiver(receiver_cfg,2,7,0x1f);
      protocol_sendcfg_attr(receiver_cfg,1,0,0,0);
      protocol_sendcfg_version(receiver_cfg,1);
      protocol_send(receiver_cfg,k_armor_cmd_cpuid_report,&reply_module_id,0xd);
      armor_cpuid_to_hex(cfg,acq_idx);
      g_armor_autoid_deadline_ms = get_systemtime_ms(1);
    }
    g_armor_autoid_state = 4;
    break;
  case 4:
    work_u = get_systemtime_ms(1);
    if (g_armor_autoid_deadline_ms + 1000U < work_u) {
      g_armor_autoid_state = 1;
      return;
    }
    return;
  case 5:
    offline_cnt = '\0';
    p_module_num = (byte *)RobotCfgTab_GetModuleNum();
    module_num_lo = *p_module_num;
    module_num_hi = *p_module_num;
    work_u = 0;
    while (loop_more = work_u < (module_num_lo & 0xf) + (uint)(module_num_hi >> 4), work_u = work_u + 1, loop_more) {
      work_i = module_state_errno_get(work_u & 0xff);
      if ((work_i != 0) || (work_i = RobotState_ModuleIsOnLine(work_u & 0xff), work_i == 0)) {
        offline_cnt = offline_cnt + '\x01';
      }
    }
    if (offline_cnt != '\0') {
      g_armor_autoid_retry = 0;
      return;
    }
    if (g_armor_autoid_retry < 5) {
      g_armor_autoid_retry = g_armor_autoid_retry + 1;
      return;
    }
    g_armor_autoid_retry = 0;
    g_armor_autoid_state = 1;
  }
  return;
}



/* ===== UNIT END 0042e398_armor_loop_handler ===== */
/* ===== UNIT BEGIN 0042fc10_IR_init BYTES=137 SHA256=d45d2d35ab272b3581b15f3cff5062c2528dc164d51ac2b01eb765d62ab8ba12 ===== */
/* 0042fc10 IR_init */

void IR_init(void)

{
  event_publisher_init(&g_ir_event_publisher,0x20000003,4);
  lib_ir_init();
  return;
}



/* ===== UNIT END 0042fc10_IR_init ===== */
/* ===== UNIT BEGIN 0042fc3c_IR_UpdateData BYTES=501 SHA256=8b27406dbd59e7a19444994c20d06473d774cc9e479582f8590974379fe5d76d ===== */
/* 0042fc3c IR_UpdateData */

void IR_UpdateData(void)

{
  int read_len;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define ir_event_data (*( char (*)[4] )( __frame + 0 ))
#define ir_event_value (*( undefined4 * )( __frame + 4 ))

  read_len = lib_ir_read(ir_event_data);
  if (0 < read_len) {
    if (ir_event_data[0] == '\x01') {
      g_ir_raw_data = ir_event_value;
      return;
    }
    if (ir_event_data[0] == '\x02') {
      return;
    }
  }
  g_ir_raw_data = 0;
  return;
}



/* ===== UNIT END 0042fc3c_IR_UpdateData ===== */
/* ===== UNIT BEGIN 0042fc94_IR_GetCode BYTES=648 SHA256=099e5e335a299837504e79d63cac87c55df3d3cced81c877468c115717d501f7 ===== */
/* 0042fc94 IR_GetCode */

void IR_GetCode(void)

{
  int crc_status;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define ir_word_be (*( uint * )( __frame + 0 ))
#define ir_code_out (*( uint (*)[2] )( __frame + 4 ))

  ir_word_be = g_ir_raw_data << 0x18 | g_ir_raw_data >> 0x18 | (g_ir_raw_data & 0xff0000) >> 8 |
             (g_ir_raw_data & 0xff00) << 8;
  ir_code_out[0] = 0;
  crc_status = verify_crc8(&ir_word_be,4);
  if (crc_status == 0) {
    ir_code_out[0] = 0;
  }
  else {
    ir_code_out[0] = g_ir_raw_data & 0xffffff;
    event_publish(&g_ir_event_publisher,ir_code_out,4);
  }
  g_ir_code = ir_code_out[0];
  return;
}



/* ===== UNIT END 0042fc94_IR_GetCode ===== */
