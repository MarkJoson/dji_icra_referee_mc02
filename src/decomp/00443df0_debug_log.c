/* 00443df0 debug_log */

#define k_debug_source_count 0xc /* source table entries / per-entry stride */
#define k_debug_msg_buf_size 0x200 /* 512-byte log message buffer */
#define k_debug_flags_mask 0x1f /* low 5 bits carry severity flags */
#define k_proto_cmd_log_cfg 0x82 /* protocol cmd: log config header */
#define k_proto_cmd_log_text 0x2c /* protocol cmd: log text body */
#define k_debug_text_len_mask 0xffff /* text length is 16-bit */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int debug_log(uint severity,char *fmt,undefined4 arg0,undefined4 arg1)

{
  int next_idx;
  int work;
  uint written;
  uint *p_source_entry;
  char *module_name;
  undefined4 va_arg0;
  undefined4 va_arg1;
  char msg_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define tx_hdr0 (*( undefined4 * )( __frame + 0 ))
#define tx_hdr1 (*( undefined4 * )( __frame + 4 ))
#define tx_hdr2 (*( undefined4 * )( __frame + 8 ))
#define tx_hdr3 (*( undefined4 * )( __frame + 12 ))
#define tx_hdr4 (*( undefined4 * )( __frame + 16 ))
#define tx_hdr5 (*( undefined4 * )( __frame + 20 ))

  undefined4 *va_list_ptr;
  
  /* Format a log line with module/source/severity fields and send it over the protocol. */
  if (severity <= g_debug_log_severity_threshold) {
    work = 0;
    do {
      next_idx = work + 1;
      if (g_debug_log_cfg_word >> 0x18 == *(uint *)(&k_debug_log_module_id_table + work * 8)) {
        module_name = (&p_debug_log_module_name_table)[work * 2];
        goto LAB_00443e60;
      }
      work = next_idx;
    } while (next_idx != 8);
    module_name = (char *)0x0;
LAB_00443e60:
    p_source_entry = &k_debug_log_source_table;
    work = 0;
    do {
      if (((g_debug_log_cfg_word >> 8 & 0xff) == *p_source_entry) &&
         ((g_debug_log_cfg_word >> 5 & 7) == (uint)*(byte *)(p_source_entry + 1))) {
        if (module_name == (char *)0x0) {
          return -1;
        }
        va_arg0 = arg0;
        va_arg1 = arg1;
        work = snprintf(msg_buf,k_debug_msg_buf_size,"%s;%d;%s;%d;%08x;%08x;%d;",module_name,
                         g_debug_log_cfg_word >> 0x10 & 0xff,&k_debug_log_source_names + work * k_debug_source_count,
                         g_debug_log_cfg_word & k_debug_flags_mask,g_debug_log_cfg_arg6,g_debug_log_cfg_arg7,severity);
        va_list_ptr = &va_arg0;
        written = vsnprintf(msg_buf + work,k_debug_msg_buf_size - work,fmt,va_list_ptr);
        if (0 < work) {
          tx_hdr0 = 0;
          tx_hdr1 = 0;
          tx_hdr2 = 0;
          tx_hdr3 = 0;
          tx_hdr4 = 0;
          tx_hdr5 = 0;
          protocol_sendcfg_receiver(&tx_hdr0,k_proto_cmd_log_cfg,0,0);
          protocol_send_v0(&tx_hdr0,k_proto_cmd_log_text,msg_buf,work + (written & k_debug_text_len_mask));
        }
        return work;
      }
      work = work + 1;
      p_source_entry = p_source_entry + 3;
    } while (work != k_debug_source_count);
  }
  return -1;
}


