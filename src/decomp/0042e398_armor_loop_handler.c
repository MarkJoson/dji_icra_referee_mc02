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
      heap_free();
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


