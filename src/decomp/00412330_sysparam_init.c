/* 00412330 sysparam_init */

/* file-local sysparam constants */
#define k_sysparam_block_size 0x54 /* persisted sysparam block bytes (param id 1) */
#define k_sysparam_format_magic 0x18 /* g_sysparam_magic format marker written by init */
#define k_factory_param_magic 0x7e5 /* factory_param flag value (param id 0xd) */
#define k_mark_timestamp_default 0xe409ff5d /* default mark-timestamp magic word */
#define k_loader_param_buf_size 0x28 /* stack buffer for /etc/robomaster/config/loader_param */
#define k_version_invalid 0xffffffff /* app/loader version when the file is missing */

void sysparam_init(void)

{ extern void dbgv(const char*,unsigned); unsigned entry_ra;
  int read_rv;
  unsigned char __pad16[16]; unsigned char __frame[56];
#define loader_param_buf (*( undefined4 * )( __frame + 0 )) /* loader version word */
#define loader_param_appver (*( undefined4 * )( __frame + 4 )) /* app version word */

  { __asm__ volatile("move %0,$31":"=r"(entry_ra)); }
  { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_entry",r); dbgv("sp_exp0",entry_ra); }
  read_rv = param_read(0,1,&g_sysparam_magic); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_a",r); }
  if (read_rv < 0) {
    memset(&g_sysparam_magic,0,k_sysparam_block_size);
    g_sysparam_magic = k_sysparam_format_magic;
    g_sysparam_version = 7;
    g_sysparam_robot_type = 1;
    g_sysparam_robot_id = 1;
    g_sysparam_identity_reserved = 1;
    memcpy(&g_sysparam_remember_ssid,"uNkNoWn1297nxiFwp2Lk",0x15); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_b",r); }
    g_sysparam_ssid_tail0 = 0;
    g_sysparam_ssid_tail1 = 0;
    g_sysparam_ssid_tail2 = 0;
    g_sysparam_robot_color = 1;
    g_sysparam_mark_timestamp = k_mark_timestamp_default;
    g_sysparam_dirty = '\x01';
    g_sysparam_mark_timestamp_valid = 1;
  }
  if ((g_sysparam_magic != -0xdc5904f) && (g_sysparam_version != 7)) { { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_c",r); }
    memset(&g_sysparam_magic,0,k_sysparam_block_size);
    g_sysparam_version = 7;
    g_sysparam_robot_type = 1;
    g_sysparam_robot_id = 1;
    g_sysparam_identity_reserved = 1;
    g_sysparam_magic = k_sysparam_format_magic;
    memcpy(&g_sysparam_remember_ssid,"uNkNoWn1297nxiFwp2Lk",0x15);
    g_sysparam_ssid_tail0 = 0;
    g_sysparam_ssid_tail1 = 0;
    g_sysparam_ssid_tail2 = 0;
    g_sysparam_robot_color = 1;
    g_sysparam_mark_timestamp = k_mark_timestamp_default;
    g_sysparam_mark_timestamp_valid = 1;
    read_rv = param_dalete_all(0);
    if (read_rv != -1) {
      g_sysparam_dirty = '\x01';
    }
  }
  memset(&loader_param_buf,0,k_loader_param_buf_size); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_d",r); }
  read_rv = file_fread("/etc/robomaster/config/loader_param",&loader_param_buf,10,0);
  if (read_rv < 1) {
    g_sysparam_app_version = k_version_invalid;
    g_sysparam_loader_version = k_version_invalid;
  }
  else {
    g_sysparam_app_version = loader_param_appver;
    g_sysparam_loader_version = loader_param_buf;
  }
  if (g_sysparam_dirty != '\0') {
    param_write(0,1,&g_sysparam_magic,k_sysparam_block_size);
  }
  param_read(0,0xd,&factory_param); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_e",r); }
  if (factory_param != k_factory_param_magic) {
    factory_param = k_factory_param_magic;
    g_sysparam_factory_pending = 1;
    param_write(0,0xd,&factory_param,4);
  }
  pthread_mutex_init((pthread_mutex_t *)&g_sysparam_mutex,(pthread_mutexattr_t *)0x0); { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_f",r); }
  { unsigned r; __asm__ volatile("lw %0,140($30)":"=r"(r)); dbgv("sp_slot",r); dbgv("sp_exp",entry_ra); }
  return;
}


