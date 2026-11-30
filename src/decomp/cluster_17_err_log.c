/* Cluster: err_log
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0042fb9c_coredump_init BYTES=172 SHA256=0785334397bd1af589cc595d9c80612332da876349d7379aeef38ecdd2d9f8b9 ===== */
/* 0042fb9c coredump_init */

void coredump_init(void)

{
  undefined4 enable;
  
  enable = sysparam_get_coredump_enable();
  set_coredump_enable(enable,0);
  return;
}



/* ===== UNIT END 0042fb9c_coredump_init ===== */
/* ===== UNIT BEGIN 0042fbf4_coredump_clear BYTES=115 SHA256=04fb54a186d4361c346cec442d540acec91f14b8b2305fb093b18ecb918bc250 ===== */
/* 0042fbf4 coredump_clear */

void coredump_clear(void)

{
  fix_system("rm -rf /root/corefile/*");
  return;
}



/* ===== UNIT END 0042fbf4_coredump_clear ===== */
/* ===== UNIT BEGIN 0042fc00_coredump_test BYTES=141 SHA256=3016268148f8b4f635fadd317126aae4f38ce29f37c6a948d05f6ca9a330024b ===== */
/* 0042fc00 coredump_test */

void coredump_test(void)

{
  int entry_zero_reg;
  
  *(undefined4 *)(entry_zero_reg + -1) = 1;
  return;
}



/* ===== UNIT END 0042fc00_coredump_test ===== */
/* ===== UNIT BEGIN 004412e0_printd_level_set BYTES=114 SHA256=5b5e6272a62ee03779b5093fe284f5aa9ff0f83863cf3485b5b44af6cc3fbfb7 ===== */
/* 004412e0 printd_level_set */

void printd_level_set(undefined4 level)

{
  printd_level = level;
  return;
}



/* ===== UNIT END 004412e0_printd_level_set ===== */
/* ===== UNIT BEGIN 004412ec_printd_level_get BYTES=97 SHA256=9eaab1e85f55349b52b3d82fa3cc730c2e885c604fb0034926c14daff2d62f52 ===== */
/* 004412ec printd_level_get */

undefined4 printd_level_get(void)

{
  return printd_level;
}



/* ===== UNIT END 004412ec_printd_level_get ===== */
/* ===== UNIT BEGIN 00441360_FUN_00441360 BYTES=735 SHA256=13d858cbad81031194b291ed479d59720c5979a8a7ff73391530f259800dbab1 ===== */
/* 00441360 err_doit (was FUN_00441360) */

#define k_err_msg_max 0xfff /* vsnprintf bound for the 4100-byte message buffer */
void err_doit(int with_errno,int errnum,char *fmt,__gnuc_va_list ap) __asm__("FUN_00441360");
void err_doit(int with_errno,int errnum,char *fmt,__gnuc_va_list ap)

{
  size_t msg_len;
  char *err_str;
  char msg_buf [4100];
  
  /* Format the message; optionally append ": strerror(errnum)". */
  vsnprintf(msg_buf,k_err_msg_max,fmt,ap);
  if (with_errno != 0) {
    msg_len = strlen(msg_buf);
    err_str = strerror(errnum);
    snprintf(msg_buf + msg_len,k_err_msg_max - msg_len,": %s",err_str);
  }
  strcat(msg_buf,"\r\n");
  fflush(stdout);
  fputs(msg_buf,stderr);
  fflush((FILE *)0x0);
  return;
}



/* ===== UNIT END 00441360_FUN_00441360 ===== */
/* ===== UNIT BEGIN 0044140c_err_ret BYTES=396 SHA256=9182799a418cbec0f627c79724f90cf484b3163981dc581cafafd81a86d2e940 ===== */
/* 0044140c err_ret */

void err_ret(undefined4 fmt,undefined4 arg0,undefined4 arg1,undefined4 arg2)

{
  int_u *p_errno;
  undefined4 va_arg0;
  undefined4 va_arg1;
  undefined4 va_arg2;
  
  /* fmt + three register varargs, reported together with errno. */
  va_arg0 = arg0;
  va_arg1 = arg1;
  va_arg2 = arg2;
  p_errno = __errno_location();
  err_doit(1,*p_errno,fmt,&va_arg0);
  return;
}



/* ===== UNIT END 0044140c_err_ret ===== */
/* ===== UNIT BEGIN 00441460_err_sys BYTES=559 SHA256=2f76407b14a216a612c30432446672fa4c809e93148b82b8aefabe27b4d366b7 ===== */
extern void dbgv(const char*,unsigned);
/* 00441460 err_sys */

void err_sys(undefined4 fmt,undefined4 arg0,undefined4 arg1,undefined4 arg2)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  int_u *p_errno;
  undefined4 va_arg0;
  undefined4 va_arg1;
  undefined4 va_arg2;
  
  /* fmt + three register varargs, reported with errno, then exit(1). */
  va_arg0 = arg0;
  va_arg1 = arg1;
  va_arg2 = arg2;
  p_errno = __errno_location();
  err_doit(1,*p_errno,fmt,&va_arg0);
                    /* WARNING: Subroutine does not return */
  exit(1);
}



/* ===== UNIT END 00441460_err_sys ===== */
/* ===== UNIT BEGIN 004414a8_err_cont BYTES=116 SHA256=28e564d78338939ab0daeadd4d9b63695215a048a4b5789bf9722d074325ffbc ===== */
/* 004414a8 err_cont */

void err_cont(undefined4 errnum,undefined4 fmt)

{
  err_doit(1,errnum,fmt);
  return;
}



/* ===== UNIT END 004414a8_err_cont ===== */
/* ===== UNIT BEGIN 004414e4_err_exit BYTES=274 SHA256=a6d2056e3f4f11a63b4bfaa173e0e4712f8e44149fa60d1e91718d8253b98d4e ===== */
extern void dbgv(const char*,unsigned);
/* 004414e4 err_exit */

void err_exit(undefined4 errnum,undefined4 fmt)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  err_doit(1,errnum,fmt);
                    /* WARNING: Subroutine does not return */
  exit(1);
}



/* ===== UNIT END 004414e4_err_exit ===== */
/* ===== UNIT BEGIN 00441518_err_dump BYTES=461 SHA256=53f619086e78ecb9e0a674dce66769d5fe0f772f15db6ebf4eaa18e4e8f78b88 ===== */
/* 00441518 err_dump */

void err_dump(undefined4 fmt,undefined4 arg0,undefined4 arg1,undefined4 arg2)

{
  int_u *p_errno;
  undefined4 va_arg0;
  undefined4 va_arg1;
  undefined4 va_arg2;
  
  /* fmt + three register varargs, reported together with errno. */
  va_arg0 = arg0;
  va_arg1 = arg1;
  va_arg2 = arg2;
  p_errno = __errno_location();
  err_doit(1,*p_errno,fmt,&va_arg0);
                    /* WARNING: Subroutine does not return */
  abort();
}



/* ===== UNIT END 00441518_err_dump ===== */
/* ===== UNIT BEGIN 00441560_err_msg BYTES=91 SHA256=9b526d36eb462c1bd70cd71a0eca032217727ac4532545484a7a45cb0a461ef5 ===== */
/* 00441560 err_msg */

void err_msg(undefined4 fmt)

{
  err_doit(0,0,fmt);
  return;
}



/* ===== UNIT END 00441560_err_msg ===== */
/* ===== UNIT BEGIN 0044159c_err_quit BYTES=251 SHA256=a73b883ef6504e1424a07781b2435c83be72cadf802ce71dbd3a5d465aed9adb ===== */
extern void dbgv(const char*,unsigned);
/* 0044159c err_quit */

void err_quit(undefined4 fmt)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  err_doit(0,0,fmt);
                    /* WARNING: Subroutine does not return */
  exit(1);
}



/* ===== UNIT END 0044159c_err_quit ===== */
/* ===== UNIT BEGIN 00443d90_debug_log_init BYTES=543 SHA256=de9dde9c7f54a3d6475a6b86043bcab9511a8645b1fb03bd703ab9c0d3ad0600 ===== */
/* 00443d90 debug_log_init */

#define k_debug_flags_mask 0x1f /* low 5 bits of the severity byte carry flags */

undefined4
debug_log_init(undefined1 init_word,undefined1 source_id,undefined1 log_code,char severity,byte flags,
              undefined4 arg6,undefined4 arg7)

{
  g_debug_log_cfg_word_init = init_word;
  g_debug_log_cfg_severity = severity << 5 | flags & k_debug_flags_mask;
  g_debug_log_cfg_source = source_id;
  g_debug_log_cfg_arg6 = arg6;
  g_debug_log_cfg_code = log_code;
  g_debug_log_cfg_arg7 = arg7;
  return 0;
}



/* ===== UNIT END 00443d90_debug_log_init ===== */
/* ===== UNIT BEGIN 00443dd4_debug_log_severit_set BYTES=150 SHA256=9f94d24f875ee99557f6e0ed8e5186d3e88454ecabed33318afc130390f9e2b6 ===== */
/* 00443dd4 debug_log_severit_set */

void debug_log_severit_set(undefined4 threshold)

{
  g_debug_log_severity_threshold = threshold;
  return;
}



/* ===== UNIT END 00443dd4_debug_log_severit_set ===== */
/* ===== UNIT BEGIN 00443de0_debug_log_severit_get BYTES=125 SHA256=d1efc672f03603f1bddf8d93927fb9024b84f3bbd3c54dc5a5943aea072d2849 ===== */
/* 00443de0 debug_log_severit_get */

undefined4 debug_log_severit_get(void)

{
  return g_debug_log_severity_threshold;
}



/* ===== UNIT END 00443de0_debug_log_severit_get ===== */
/* ===== UNIT BEGIN 00443df0_debug_log BYTES=2961 SHA256=2c55c19f4baaf3efbf000b351ad14bcadaca3364f5671aa08d7ae176ce346c46 ===== */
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



/* ===== UNIT END 00443df0_debug_log ===== */
/* ===== UNIT BEGIN 00443fb0_debug_log_binary BYTES=635 SHA256=1c12c537e2002e200b94c55bca58ae7ca4f6b70b1216fa6dd213af25f77c5033 ===== */
/* 00443fb0 debug_log_binary */

#define k_debug_bin_err 0xffffffff /* -1: null argument */
#define k_proto_cmd_log_bin_cfg 0x83 /* protocol cmd: binary log config */
#define k_proto_cmd_log_bin 0x2d /* protocol cmd: binary log body */

undefined4 debug_log_binary(int data,int len)

{
  undefined4 rc;
  undefined1 tx_buf [28];
  
  /* Send a raw binary log blob over the config/log protocol pair. */
  if ((data == 0) || (len == 0)) {
    rc = k_debug_bin_err;
  }
  else {
    protocol_sendcfg_receiver(tx_buf,k_proto_cmd_log_bin_cfg,0,0);
    protocol_send_v0(tx_buf,k_proto_cmd_log_bin,data,len);
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 00443fb0_debug_log_binary ===== */
