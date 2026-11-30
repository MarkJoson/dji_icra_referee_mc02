/* Cluster: sysparam
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 004121a0_FUN_004121a0 BYTES=665 SHA256=bb9c50ab58fe41eedf9c3246bcc5b74b9383420a5a9ff647226d17dd2b52415c ===== */
/* 004121a0 module_state_poll_thread (was FUN_004121a0) */
void module_state_poll_thread(void) __asm__("FUN_004121a0");
void module_state_poll_thread(void)

{
  short tick_countdown;
  undefined1 sendcfg_req_buf [24]; /* sendcfg packet scratch */
  undefined1 cmd1500_payload [8]; /* payload for cmd 0x1500 */
  
  tick_countdown = 2;
  do {
    if (tick_countdown == 0) {
      cmd1500_payload[0] = 0;
      tick_countdown = 2;
      protocol_sendcfg_receiver(sendcfg_req_buf,0xff,7,0x1f);
      protocol_send_v0(sendcfg_req_buf,0x1500,cmd1500_payload,1);
    }
    else {
      tick_countdown = tick_countdown + -1;
    }
    sleepms(100);
  } while( true );
}



/* ===== UNIT END 004121a0_FUN_004121a0 ===== */
/* ===== UNIT BEGIN 00412330_sysparam_init BYTES=3750 SHA256=91a309b0c318c34c1a27c33d46d926181aafe438e0b3cbeb74ef1badbbcfcb5d ===== */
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



/* ===== UNIT END 00412330_sysparam_init ===== */
/* ===== UNIT BEGIN 00412554_sysparam_save BYTES=1284 SHA256=e0eb8cb777bf22572ec043aff4e4889f8edade9df6579bae3671503f6fa32b9c ===== */
/* 00412554 sysparam_save */

/* file-local sysparam constants */
#define k_sysparam_block_size 0x54 /* persisted sysparam block bytes (param id 1) */
#define k_sysparam_save_retries '\x04' /* write/verify attempts before reporting failure */

undefined4 sysparam_save(void)

{
  undefined4 save_result;
  int compare_result;
  char retry_count;
  undefined1 param_snapshot [88]; /* persisted block read back for verify */
  
  save_result = 0;
  if (g_sysparam_dirty != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
    param_read(0,1,param_snapshot);
    compare_result = memcmp(param_snapshot,&g_sysparam_magic,k_sysparam_block_size);
    save_result = 0;
    if (compare_result != 0) {
      retry_count = k_sysparam_save_retries;
      save_result = 0;
      while (retry_count = retry_count + -1, retry_count != '\0') {
        param_write(0,1,&g_sysparam_magic,k_sysparam_block_size);
        param_read(0,1,param_snapshot);
        compare_result = memcmp(param_snapshot,&g_sysparam_magic,k_sysparam_block_size);
        if (compare_result == 0) {
          g_sysparam_dirty = '\0';
          break;
        }
        save_result = 0xffffffff;
      }
    }
    pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  }
  return save_result;
}



/* ===== UNIT END 00412554_sysparam_save ===== */
/* ===== UNIT BEGIN 0041264c_sysparam_read BYTES=109 SHA256=900948613eefb5212c2d4b085a9cfa29e9fa2ed8b49245579c1bf8b06e749449 ===== */
/* 0041264c sysparam_read */

void sysparam_read(void)

{
  param_read(0,1,&g_sysparam_magic);
  return;
}



/* ===== UNIT END 0041264c_sysparam_read ===== */
/* ===== UNIT BEGIN 00412660_sysparam_get_loaderver BYTES=122 SHA256=df506f7c681f29cad3d420376b7aa80e35bd13e746313148cc4f674e8532d629 ===== */
/* 00412660 sysparam_get_loaderver */

undefined4 sysparam_get_loaderver(void)

{
  return g_sysparam_loader_version;
}



/* ===== UNIT END 00412660_sysparam_get_loaderver ===== */
/* ===== UNIT BEGIN 00412670_sysparam_get_appver BYTES=113 SHA256=6c0ef4e7d3b8ddd9c12582b37c134bec0268294eba7e197108eb8d76e4c7ecfb ===== */
/* 00412670 sysparam_get_appver */

undefined4 sysparam_get_appver(void)

{
  return g_sysparam_app_version;
}



/* ===== UNIT END 00412670_sysparam_get_appver ===== */
/* ===== UNIT BEGIN 00412680_sysparam_get_identity BYTES=330 SHA256=5cd81a172d46352e6fb7093f5cb70ceef9fdfd52ce67bde69f6ede20064cb55c ===== */
/* 00412680 sysparam_get_identity */

/* out_identity: 5-byte robot identity output buffer */

void sysparam_get_identity(void *out_identity)

{
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  memcpy(out_identity,&g_sysparam_robot_type,5);
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}



/* ===== UNIT END 00412680_sysparam_get_identity ===== */
/* ===== UNIT BEGIN 004126cc_sysparam_set_robottype BYTES=359 SHA256=e02e528a2222cd169de86c1007ee6273045e3c45991bce8f949b92868ee28a9c ===== */
/* 004126cc sysparam_set_robottype */

/* robot_type: robot type id persisted under the sysparam mutex */

void sysparam_set_robottype(undefined1 robot_type)

{
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_robot_type = robot_type;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}



/* ===== UNIT END 004126cc_sysparam_set_robottype ===== */
/* ===== UNIT BEGIN 00412718_sysparam_set_robotid BYTES=1705 SHA256=657034808f72ebd975d26356e9d9d52733c81c5ffe81470861585308c24ad8e6 ===== */
/* 00412718 sysparam_set_robotid */

/* file-local robot-id scheme constants */
#define k_robot_id_scheme2_max 0xc9 /* ids below this belong to the 101..200 second scheme */
#define k_robot_id_scheme2_offset 0x9c /* subtract 100 modulo 256 to normalize scheme 2 ids */

void sysparam_set_robotid(byte robot_id)

{
  byte lookup_id;
  uint robot_type;
  
  if (robot_id < k_robot_id_scheme2_max) {
    lookup_id = robot_id;
    if (100 < robot_id) {
      lookup_id = robot_id + k_robot_id_scheme2_offset;
    }
    switch(lookup_id) {
    case 1:
      robot_type = 2;
      break;
    case 2:
      robot_type = 3;
      break;
    case 3:
    case 4:
    case 5:
      robot_type = 1;
      break;
    case 6:
      robot_type = 5;
      break;
    case 7:
      robot_type = 4;
      break;
    case 8:
      robot_type = 6;
      break;
    case 9:
      robot_type = 7;
      break;
    case 10:
      robot_type = 0x80;
      break;
    case 0xb:
      robot_type = 8;
      break;
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
      goto switchD_00412788_caseD_c;
    default:
      robot_type = 0;
    }
  }
  else {
switchD_00412788_caseD_c:
    robot_type = (uint)g_sysparam_robot_type;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  if (2 < robot_type - 1) {
    g_sysparam_fun_mask = g_sysparam_fun_mask & 0xfffffff7;
  }
  g_sysparam_robot_color = '\x01';
  if (100 < robot_id) {
    g_sysparam_robot_color = (robot_id < k_robot_id_scheme2_max) << 1;
  }
  g_sysparam_robot_type = (byte)robot_type;
  g_sysparam_dirty = 1;
  g_sysparam_robot_id = robot_id;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}



/* ===== UNIT END 00412718_sysparam_set_robotid ===== */
/* ===== UNIT BEGIN 00412860_sysparam_get_robottype BYTES=118 SHA256=15db8be2a6c47a88d23d7e1cbf72a052845c73747da6cd9d2bf9b1cd60f63a28 ===== */
/* 00412860 sysparam_get_robottype */

undefined1 sysparam_get_robottype(void)

{
  return g_sysparam_robot_type;
}



/* ===== UNIT END 00412860_sysparam_get_robottype ===== */
/* ===== UNIT BEGIN 00412870_sysparam_get_robotid BYTES=112 SHA256=80a6b7582e233e5e5bd2e346e071e24df2f0b536b7c7569eb421642804a72ff5 ===== */
/* 00412870 sysparam_get_robotid */

undefined1 sysparam_get_robotid(void)

{
  return g_sysparam_robot_id;
}



/* ===== UNIT END 00412870_sysparam_get_robotid ===== */
/* ===== UNIT BEGIN 00412880_sysparam_set_fun_en BYTES=596 SHA256=2873fff38119afe30aa734f5922390aca4968c903f56909e556dc2dae15f5e34 ===== */
/* 00412880 sysparam_set_fun_en */

/* file-local function-mask constant */
#define k_func_index_mask 0x1f /* shift amount mask for 32 function bits */

void sysparam_set_fun_en(uint func_id,char enabled)

{
  uint func_bit;
  
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  func_bit = 1 << (func_id & k_func_index_mask);
  if (enabled == '\0') {
    g_sysparam_fun_mask = ~func_bit & g_sysparam_fun_mask;
  }
  else {
    g_sysparam_fun_mask = func_bit | g_sysparam_fun_mask;
  }
  g_sysparam_dirty = 1;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}



/* ===== UNIT END 00412880_sysparam_set_fun_en ===== */
/* ===== UNIT BEGIN 00412904_sysparam_get_fun_en BYTES=273 SHA256=2d8350d9cbf9cb7a7628616b07b94fddbd1d5fce6a811f64268da0d5359e7cc5 ===== */
/* 00412904 sysparam_get_fun_en */

/* file-local function-mask constant */
#define k_func_index_mask 0x1f /* shift amount mask for 32 function bits */

bool sysparam_get_fun_en(uint func_id)

{
  return (1 << (func_id & k_func_index_mask) & g_sysparam_fun_mask) != 0;
}



/* ===== UNIT END 00412904_sysparam_get_fun_en ===== */
/* ===== UNIT BEGIN 00412920_sysparam_set_fun_mask BYTES=225 SHA256=0686102dfd816bf84d81780d5be623249118f81a5de2e6af04e3d7c176a0d1bb ===== */
/* 00412920 sysparam_set_fun_mask */

/* fun_mask: complete function mask word stored in sysparam */

void sysparam_set_fun_mask(undefined4 fun_mask)

{
  g_sysparam_fun_mask = fun_mask;
  g_sysparam_dirty = 1;
  return;
}



/* ===== UNIT END 00412920_sysparam_set_fun_mask ===== */
/* ===== UNIT BEGIN 00412938_sysparam_get_fun_mask BYTES=114 SHA256=53c30c4f62de5038379b2638edf7626e359e50852483f21b4369fc21f8402ed7 ===== */
/* 00412938 sysparam_get_fun_mask */

undefined4 sysparam_get_fun_mask(void)

{
  return g_sysparam_fun_mask;
}



/* ===== UNIT END 00412938_sysparam_get_fun_mask ===== */
/* ===== UNIT BEGIN 00412948_sysparam_set_remember_ssid BYTES=625 SHA256=f8bdaf06107cad0aeb0d254eecb9b6ae6d626ac6a8194c2ae05a839bcc42137b ===== */
/* 00412948 sysparam_set_remember_ssid */

/* file-local SSID constant */
#define k_ssid_max_len 0x18 /* stored SSID field size */

void sysparam_set_remember_ssid(char *ssid)

{
  int compare_result;
  
  compare_result = strncmp(&g_sysparam_remember_ssid,ssid,k_ssid_max_len);
  if (compare_result == 0) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  memset(&g_sysparam_remember_ssid,0,k_ssid_max_len);
  strncpy(&g_sysparam_remember_ssid,ssid,k_ssid_max_len);
  g_sysparam_ssid_tail2 = 0;
  g_sysparam_dirty = 1;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}



/* ===== UNIT END 00412948_sysparam_set_remember_ssid ===== */
/* ===== UNIT BEGIN 004129f0_sysparam_get_remember_ssid BYTES=131 SHA256=b121b8917fa22ca713cacb30839a5eddd5f8cb528e807d6f86ead1cd76551bf9 ===== */
/* 004129f0 sysparam_get_remember_ssid */

undefined * sysparam_get_remember_ssid(void)

{
  return &g_sysparam_remember_ssid;
}



/* ===== UNIT END 004129f0_sysparam_get_remember_ssid ===== */
/* ===== UNIT BEGIN 004129fc_sysparam_set_robotcolor BYTES=366 SHA256=66797f03141a262b48276f8df0654cc588a5781b93cbde58d6eba517fd41554f ===== */
/* 004129fc sysparam_set_robotcolor */

/* robot_color: robot color id persisted under the sysparam mutex */

void sysparam_set_robotcolor(undefined1 robot_color)

{
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_robot_color = robot_color;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}



/* ===== UNIT END 004129fc_sysparam_set_robotcolor ===== */
/* ===== UNIT BEGIN 00412a48_sysparam_get_robotcolor BYTES=121 SHA256=3ae09132c8733b8a272ccae930d6821a4c65061e9676bcc7c7ed48664284f53c ===== */
/* 00412a48 sysparam_get_robotcolor */

undefined1 sysparam_get_robotcolor(void)

{
  return g_sysparam_robot_color;
}



/* ===== UNIT END 00412a48_sysparam_get_robotcolor ===== */
/* ===== UNIT BEGIN 00412aac_sysparam_set_mark_timestamp BYTES=962 SHA256=619e48d5265ba72eb84f58c78a5dedbe84688290407e948ac684a682497dc17f ===== */
/* 00412aac sysparam_set_mark_timestamp */

/* file-local mark-timestamp constants */
#define k_mark_timestamp_magic (-0x1bf600a3) /* first word validating a mark-timestamp block */
#define k_mark_timestamp_size 0x15 /* mark-timestamp block bytes */
#define k_mark_ts_result_error 0xffffffff /* invalid-input result */

undefined4 sysparam_set_mark_timestamp(int_u *mark_ts)

{
  int compare_result;
  undefined4 result;
  
  if ((mark_ts == (int_u *)0x0) || (*mark_ts != k_mark_timestamp_magic)) {
    result = k_mark_ts_result_error;
  }
  else {
    compare_result = memcmp(&g_sysparam_mark_timestamp,mark_ts,k_mark_timestamp_size);
    result = 0;
    if (compare_result != 0) {
      pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
      memcpy(&g_sysparam_mark_timestamp,mark_ts,k_mark_timestamp_size);
      g_sysparam_dirty = 1;
      pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
      result = 0;
    }
  }
  return result;
}



/* ===== UNIT END 00412aac_sysparam_set_mark_timestamp ===== */
/* ===== UNIT BEGIN 00412b44_sysparam_get_mark_timestamp BYTES=1328 SHA256=a48773351ad1fe35f3f9f851c78a96e0caedeff528f9bbb9951049db058f82f9 ===== */
/* 00412b44 sysparam_get_mark_timestamp */

/* file-local mark-timestamp constants */
#define k_mark_timestamp_magic (-0x1bf600a3) /* first word validating a mark-timestamp block */
#define k_mark_timestamp_default 0xe409ff5d /* default magic written when none is stored */
#define k_mark_timestamp_size 0x15 /* mark-timestamp block bytes */

void * sysparam_get_mark_timestamp(void *out_mark_ts)

{
  unsigned char __pad16[16]; unsigned char __frame[36];
#define mark_ts_buf_magic (*( undefined4 * )( __frame + 0 )) /* magic word */
#define mark_ts_buf_flags (*( undefined4 * )( __frame + 4 ))
#define mark_ts_buf_word8 (*( undefined4 * )( __frame + 8 ))
#define mark_ts_buf_word12 (*( undefined4 * )( __frame + 12 ))
#define mark_ts_buf_word16 (*( undefined4 * )( __frame + 16 ))
#define mark_ts_buf_byte20 (*( undefined1 * )( __frame + 20 ))

  if ((g_sysparam_mark_timestamp != k_mark_timestamp_magic) && (g_sysparam_mark_timestamp_valid != '\x01')) {
    mark_ts_buf_magic = k_mark_timestamp_default;
    mark_ts_buf_word8 = 0;
    mark_ts_buf_word12 = 0;
    mark_ts_buf_word16 = 0;
    mark_ts_buf_byte20 = 0;
    mark_ts_buf_flags = 0x1000000;
    sysparam_set_mark_timestamp(&mark_ts_buf_magic);
    sysparam_save();
  }
  memcpy(out_mark_ts,&g_sysparam_mark_timestamp,k_mark_timestamp_size);
  return out_mark_ts;
}



/* ===== UNIT END 00412b44_sysparam_get_mark_timestamp ===== */
/* ===== UNIT BEGIN 00412bdc_sysparam_set_ntp_ip BYTES=395 SHA256=39dac9cf56d1d2c7719372d4c08d83a60c52e53aad960c1933be15375b741adc ===== */
/* 00412bdc sysparam_set_ntp_ip */

/* ntp_ip: NTP server address compared and persisted */

void sysparam_set_ntp_ip(int ntp_ip)

{
  if (ntp_ip == g_sysparam_ntp_ip) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_ntp_ip = ntp_ip;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  sysparam_save();
  return;
}



/* ===== UNIT END 00412bdc_sysparam_set_ntp_ip ===== */
/* ===== UNIT BEGIN 00412c58_sysparam_get_ntp_ip BYTES=108 SHA256=eed2345ec336fc83ae6e4699d973410a47b0d1b15b7519d7b6b5ba150c68dfdb ===== */
/* 00412c58 sysparam_get_ntp_ip */

undefined4 sysparam_get_ntp_ip(void)

{
  return g_sysparam_ntp_ip;
}



/* ===== UNIT END 00412c58_sysparam_get_ntp_ip ===== */
/* ===== UNIT BEGIN 00412c68_sysparam_set_coredump_enable BYTES=434 SHA256=ecc0d1a7c123f6a6489c47fe38ed70d5321df042507883a79af6e4404ff1f98e ===== */
/* 00412c68 sysparam_set_coredump_enable */

/* enable: coredump enable flag compared and persisted */

void sysparam_set_coredump_enable(char enable)

{
  if (g_sysparam_coredump_enable == enable) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_coredump_enable = enable;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  sysparam_save();
  return;
}



/* ===== UNIT END 00412c68_sysparam_set_coredump_enable ===== */
/* ===== UNIT BEGIN 00412ce4_sysparam_get_coredump_enable BYTES=135 SHA256=39c78c0900b639f285338465101efa42e36fe7473a646e4e10c44d7b4ed820a3 ===== */
/* 00412ce4 sysparam_get_coredump_enable */

undefined1 sysparam_get_coredump_enable(void)

{
  return g_sysparam_coredump_enable;
}



/* ===== UNIT END 00412ce4_sysparam_get_coredump_enable ===== */
/* ===== UNIT BEGIN 00412cf4_sysparam_show BYTES=72 SHA256=051374186d11b8e1f312dad124c1788ed7baad1d695726105f2efc7a18960b53 ===== */
/* 00412cf4 sysparam_show */

void sysparam_show(void)

{
  return;
}



/* ===== UNIT END 00412cf4_sysparam_show ===== */
/* ===== UNIT BEGIN 004131a8_FUN_004131a8 BYTES=409 SHA256=52ea72c355de1406e5249e59171efd692058912db6f5b7664bbe3d944d0acfd2 ===== */
/* 004131a8 server_heartbeat_update_handle (was FUN_004131a8) */
/* event_id: unused; payload: 0xffff heartbeat event data */

void server_heartbeat_update_handle(undefined4 event_id,int payload) __asm__("FUN_004131a8");
void server_heartbeat_update_handle(undefined4 event_id,int payload)

{
  if (*(char *)(payload + 8) == -0x80) {
    g_game_server_heartbeat_time = get_systemtime_ms(1);
  }
  return;
}



/* ===== UNIT END 004131a8_FUN_004131a8 ===== */
/* ===== UNIT BEGIN 00413530_thread_game_mon_init BYTES=239 SHA256=1ebb03ba0400316b25b71dbeeb6c7fe7f0d933026b7d489b3bdc133dd7f84459 ===== */
/* 00413530 thread_game_mon_init */

undefined4 thread_game_mon_init(void)

{
  dbgv("pcreate",(unsigned)(game_mon_loop)), pthread_create((pthread_t *)&g_game_mon_thread_id,(pthread_attr_t *)0x0,game_mon_loop,(void *)0x0);
  return 0;
}



/* ===== UNIT END 00413530_thread_game_mon_init ===== */
/* ===== UNIT BEGIN 0041c4b4_thread_gui_init BYTES=214 SHA256=61d1863a795cfeda6c39eccd69053e513524982c2c7d090920fbd761d0e852e1 ===== */
/* 0041c4b4 thread_gui_init */

undefined4 thread_gui_init(void)

{
  dbgv("pcreate",(unsigned)(gui_loop)), pthread_create((pthread_t *)&g_gui_thread_id,(pthread_attr_t *)0x0,gui_loop,(void *)0x0);
  return 0;
}



/* ===== UNIT END 0041c4b4_thread_gui_init ===== */
/* ===== UNIT BEGIN 0041c5a0_module_status_code_str_get BYTES=2637 SHA256=bc710c1061b4c69a4c22f89113cdc79ba86fa63ab8b51c6b464546e0835f3eb5 ===== */
/* 0041c5a0 module_status_code_str_get */

undefined1 * module_status_code_str_get(byte status_code) /* status_code: module status code to describe */

{
  if (status_code == 99) {
    return MODULE_STATUS_CODE_STR_63;
  }
  if (status_code < 100) {
    if (status_code == 0x51) {
      return MODULE_STATUS_CODE_STR_51;
    }
    if (status_code < 0x52) {
      if (status_code == 2) {
        return MODULE_STATUS_CODE_STR_2;
      }
      if (status_code < 3) {
        if (status_code == 0) {
          return MODULE_STATUS_CODE_STR_0;
        }
        if (status_code == 1) {
          return MODULE_STATUS_CODE_STR_1;
        }
      }
      else {
        if (status_code == 3) {
          return MODULE_STATUS_CODE_STR_3;
        }
        if (status_code == 0x50) {
          return MODULE_STATUS_CODE_STR_50;
        }
      }
    }
    else {
      if (status_code == 0x60) {
        return MODULE_STATUS_CODE_STR_60;
      }
      if (status_code < 0x61) {
        if (status_code == 0x52) {
          return MODULE_STATUS_CODE_STR_52;
        }
        if (status_code == 0x53) {
          return MODULE_STATUS_CODE_STR_53;
        }
      }
      else {
        if (status_code == 0x61) {
          return MODULE_STATUS_CODE_STR_61;
        }
        if (status_code == 0x62) {
          return MODULE_STATUS_CODE_STR_62;
        }
      }
    }
  }
  else {
    if (status_code == 0xa0) {
      return MODULE_STATUS_CODE_STR_A0;
    }
    if (status_code < 0xa1) {
      if (status_code == 0x70) {
        return MODULE_STATUS_CODE_STR_70;
      }
      if (status_code < 0x71) {
        if (status_code == 100) {
          return MODULE_STATUS_CODE_STR_64;
        }
        if (status_code == 0x65) {
          return MODULE_STATUS_CODE_STR_65;
        }
      }
      else {
        if (status_code == 0x71) {
          return MODULE_STATUS_CODE_STR_71;
        }
        if (status_code == 0x90) {
          return MODULE_STATUS_CODE_STR_90;
        }
      }
    }
    else {
      if (status_code == 0xa3) {
        return MODULE_STATUS_CODE_STR_A3;
      }
      if (status_code < 0xa4) {
        if (status_code == 0xa1) {
          return MODULE_STATUS_CODE_STR_A1;
        }
        if (status_code == 0xa2) {
          return MODULE_STATUS_CODE_STR_A2;
        }
      }
      else {
        if (status_code == 0xb0) {
          return MODULE_STATUS_CODE_STR_B0;
        }
        if (status_code == 0xff) {
          return MODULE_STATUS_CODE_STR_FF;
        }
        if (status_code == 0xaa) {
          return MODULE_STATUS_CODE_STR_AA;
        }
      }
    }
  }
  return MODULE_STATUS_CODE_STR_RES;
}



/* ===== UNIT END 0041c5a0_module_status_code_str_get ===== */
/* ===== UNIT BEGIN 004221ec_thread_hp_calc_init BYTES=248 SHA256=8794f941f0587d8f0cec3da95fb8cc711a69add1fd55094a06a75015f4b2bbfa ===== */
/* 004221ec thread_hp_calc_init */

undefined4 thread_hp_calc_init(void)

{
  dbgv("pcreate",(unsigned)(hp_calc_thread_main)), pthread_create((pthread_t *)&g_hp_calc_thread_id,(pthread_attr_t *)0x0,hp_calc_thread_main,(void *)0x0);
  return 0;
}



/* ===== UNIT END 004221ec_thread_hp_calc_init ===== */
/* ===== UNIT BEGIN 00425ad8_thread_light_manager_init BYTES=278 SHA256=b0c8eb8b60e0450fe9bac808179d4eb54e2b9b4bfd16897c3a08726001bfc47f ===== */
/* 00425ad8 thread_light_manager_init */

undefined4 thread_light_manager_init(void)

{
  dbgv("pcreate",(unsigned)(light_manager_thread_main)), pthread_create((pthread_t *)&g_light_manager_thread_id,(pthread_attr_t *)0x0,light_manager_thread_main,(void *)0x0);
  return 0;
}



/* ===== UNIT END 00425ad8_thread_light_manager_init ===== */
/* ===== UNIT BEGIN 00425ca0_FUN_00425ca0 BYTES=2271 SHA256=01373400818939d0fbef1b3dfe7cbdf3aa97d71481a11b3073c73ab5869f2415 ===== */
/* 00425ca0 module_mon_send_kick_out_state (was FUN_00425ca0) */
#define k_kick_cmd_state 0x1705
#define k_kick_cmd_pose 0x1706
#define k_kick_msg_type 0xe
void module_mon_send_kick_out_state(undefined1 kick_state) __asm__("FUN_00425ca0");
void module_mon_send_kick_out_state(undefined1 kick_state)

{
  /* wave 2: kick_state is sent on cmd 0x1705; kick_pose_pkt holds the three pose floats for cmd 0x1706. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 *p_align_tail;
  uint align_off;
  uint *p_align_word;
  char robot_id;
  uint pose_z_bits;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[5929];
#define kick_pose_pkt (*( undefined1 (*)[3] )( __frame + 0 ))
#define kick_pose_x (*( undefined4 * )( __frame + 3 ))
#define kick_pose_y (*( undefined4 * )( __frame + 7 ))
#define kick_pose_z (*( undefined4 * )( __frame + 11 ))
#define kick_state_byte (*( undefined1 * )( __frame + 20 ))
#define kick_robot_id (*( byte * )( __frame + 21 ))
#define kick_msg_type (*( undefined1 * )( __frame + 22 ))

  undefined1 pose_stage [5];

  robot_id = sysparam_get_robotid();
  kick_msg_type = k_kick_msg_type;
  kick_robot_id = robot_id - 1;
  kick_state_byte = kick_state;
  if ((6 < kick_robot_id) && (kick_robot_id = robot_id + 0xa2, 6 < (byte)(robot_id + 0x9bU))) {
    kick_state_byte = 3;
    kick_robot_id = 0;
  }
  protocol_sendcfg_receiver(sendcfg_ctx,0xe,0,0);
  protocol_send_v0(sendcfg_ctx,k_kick_cmd_state,&kick_state_byte,3);
  kick_pose_pkt[0] = kick_state;
  kick_pose_x = HOST_ENDIAN_FLOAT(0);
  kick_pose_y = HOST_ENDIAN_FLOAT(k_kickout_mode_cfg_30_f);
  kick_pose_z = HOST_ENDIAN_FLOAT(0);
  pose_z_bits = HOST_ENDIAN_FLOAT(k_kickout_mode_cfg_15_f);
  align_off = (uint)pose_stage & 3;
  p_align_word = (uint *)(pose_stage + -align_off);
  *p_align_word = *p_align_word & -1 << (4 - align_off) * 8 | pose_z_bits >> align_off * 8;
  p_align_tail = pose_stage + 3;
  align_off = (uint)p_align_tail & 3;
  *(uint *)(p_align_tail + -align_off) =
       *(uint *)(p_align_tail + -align_off) & 0xffffffffU >> (align_off + 1) * 8 | pose_z_bits << (3 - align_off) * 8;
  protocol_sendcfg_receiver(sendcfg_ctx,0xe,1,0);
  protocol_send_v0(sendcfg_ctx,k_kick_cmd_pose,kick_pose_pkt,0x13);
  return;
}



/* ===== UNIT END 00425ca0_FUN_00425ca0 ===== */
/* ===== UNIT BEGIN 00425db8_FUN_00425db8 BYTES=379 SHA256=1bc2220930bc76b5777b17dc9306f789f978ea50222c1cd36ae432b46cd4d1cc ===== */
/* 00425db8 module_mon_update_vtm_tab_cb (was FUN_00425db8) */
void module_mon_update_vtm_tab_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425db8");
void module_mon_update_vtm_tab_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the payload at +0xf. */
  robot_vtm_tab_update(event_msg + 0xf);
  return;
}



/* ===== UNIT END 00425db8_FUN_00425db8 ===== */
/* ===== UNIT BEGIN 00425dc0_FUN_00425dc0 BYTES=417 SHA256=7f55417ec493509d49c74d817c283b37a73a5c8e3c116b6516b70cdd22c5efee ===== */
/* 00425dc0 module_mon_set_mark_timestamp_cb (was FUN_00425dc0) */
void module_mon_set_mark_timestamp_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425dc0");
void module_mon_set_mark_timestamp_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the payload at +0xf. */
  sysparam_set_mark_timestamp(event_msg + 0xf);
  sysparam_save();
  return;
}



/* ===== UNIT END 00425dc0_FUN_00425dc0 ===== */
/* ===== UNIT BEGIN 00425ddc_FUN_00425ddc BYTES=787 SHA256=2e381ece1564a228452dc1054c9b778459f621ef90f10db2144b032c50cb49d1 ===== */
/* 00425ddc module_mon_get_mark_timestamp_cb (was FUN_00425ddc) */
#define k_mark_ts_cmd 0x33
void module_mon_get_mark_timestamp_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425ddc");
void module_mon_get_mark_timestamp_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the mark-timestamp reply header. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  undefined1 mark_ts_buf [24];
  
  sysparam_get_mark_timestamp(mark_ts_buf);
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_mark_ts_cmd,mark_ts_buf,0x15);
  return;
}



/* ===== UNIT END 00425ddc_FUN_00425ddc ===== */
/* ===== UNIT BEGIN 00425e30_FUN_00425e30 BYTES=1201 SHA256=f472f70b09b1f6b32981fb17b7f6f698c36616d5f18be40dfdcb2857b6c70761 ===== */
/* 00425e30 module_mon_get_rootfs_version_cb (was FUN_00425e30) */
#define k_rootfs_ver_cmd 0x140e
void module_mon_get_rootfs_version_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425e30");
void module_mon_get_rootfs_version_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: rootfs_ver_buf* form the 16-byte rootfs version reply buffer. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int ver_len_ret;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[5150];
#define rootfs_ver_buf0 (*( undefined4 * )( __frame + 0 ))
#define rootfs_ver_buf1 (*( undefined4 * )( __frame + 4 ))
#define rootfs_ver_buf2 (*( undefined4 * )( __frame + 8 ))
#define rootfs_ver_buf3 (*( undefined4 * )( __frame + 12 ))

  rootfs_ver_buf0 = 0;
  rootfs_ver_buf1 = 0;
  rootfs_ver_buf2 = 0;
  rootfs_ver_buf3 = 0;
  ver_len_ret = get_rootfs_version(&rootfs_ver_buf0,0x10);
  if (-1 < ver_len_ret) {
    protocol_sendcfg_receiver
              (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
               *(byte *)(event_msg + 9) & 0x1f);
    protocol_send_v0(sendcfg_ctx,k_rootfs_ver_cmd,&rootfs_ver_buf0,0x10);
  }
  return;
}



/* ===== UNIT END 00425e30_FUN_00425e30 ===== */
/* ===== UNIT BEGIN 00425e9c_FUN_00425e9c BYTES=999 SHA256=904d4dbbbee1316c0d5ab0681299931638e1743af218a4db50c098f38d151529 ===== */
/* 00425e9c module_mon_get_country_code_cb (was FUN_00425e9c) */
#define k_country_code_get_cmd 0x1407
void module_mon_get_country_code_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425e9c");
void module_mon_get_country_code_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: country_code is stored byte-swapped for the cmd 0x1407 reply. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint country_code;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define country_code_be (*( uint (*)[2] )( __frame + 0 ))
  country_code = get_country_code();
  country_code_be[0] = country_code << 0x18 | country_code >> 0x18 | country_code >> 8 & 0xff00 | (country_code & 0xff00) << 8;
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_country_code_get_cmd,country_code_be,4);
  return;
}



/* ===== UNIT END 00425e9c_FUN_00425e9c ===== */
/* ===== UNIT BEGIN 00425f14_FUN_00425f14 BYTES=1270 SHA256=c052a857298de12c16f48c5e41b70c8f8a56813930b0096817168c425eaa0ebf ===== */
/* 00425f14 module_mon_set_country_code_cb (was FUN_00425f14) */
#define k_country_code_set_cmd 0x1406
void module_mon_set_country_code_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425f14");
void module_mon_set_country_code_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: country_code comes from the payload; set_result is the 1-byte apply status. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint country_code;
  int apply_ret;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define set_result (*( undefined1 (*)[8] )( __frame + 0 ))
  country_code = *(uint *)(event_msg + 0xf);
  country_code = country_code << 0x18 | country_code >> 0x18 | country_code >> 8 & 0xff00 | (country_code & 0xff00) << 8;
  *(uint *)(event_msg + 0xf) = country_code;
  set_result[0] = 0;
  apply_ret = set_country_code(country_code,1);
  if (apply_ret != *(int_u *)(event_msg + 0xf)) {
    set_result[0] = 1;
  }
  set_country_code(*(int_u *)(event_msg + 0xf),0);
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_country_code_set_cmd,set_result,1);
  return;
}



/* ===== UNIT END 00425f14_FUN_00425f14 ===== */
/* ===== UNIT BEGIN 00425fb4_FUN_00425fb4 BYTES=735 SHA256=ae4d3ea352c7c90fc09f709c7cdef51baa912a879bcd008a3b5e0e4481f4b175 ===== */
/* 00425fb4 module_mon_get_wifi_mac_cb (was FUN_00425fb4) */
#define k_wifi_mac_get_cmd 0x1404
void module_mon_get_wifi_mac_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425fb4");
void module_mon_get_wifi_mac_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the reply header. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  undefined1 mac_buf [8];
  
  wifi_get_mac(mac_buf);
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_wifi_mac_get_cmd,mac_buf,6);
  return;
}



/* ===== UNIT END 00425fb4_FUN_00425fb4 ===== */
/* ===== UNIT BEGIN 00426008_FUN_00426008 BYTES=1252 SHA256=08a407bd6d33b99b4bd937c623bec1ea24b28fe6669aa0d5a5e85d17eda8686d ===== */
/* 00426008 module_mon_set_wifi_mac_cb (was FUN_00426008) */
#define k_wifi_mac_set_cmd 0x1401
void module_mon_set_wifi_mac_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426008");
void module_mon_set_wifi_mac_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: set_result is the 1-byte wifi MAC apply status sent on cmd 0x1401. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int set_ret;
  undefined1 sendcfg_ctx [24];
  char mac_str [20];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define set_result (*( undefined1 (*)[4] )( __frame + 0 ))
  set_result[0] = 0;
  sprintf(mac_str,"%02x:%02x:%02x:%02x:%02x:%02x",(uint)*(byte *)(event_msg + 0xf),
          (uint)*(byte *)(event_msg + 0x10),(uint)*(byte *)(event_msg + 0x11),
          (uint)*(byte *)(event_msg + 0x12),(uint)*(byte *)(event_msg + 0x13),
          (uint)*(byte *)(event_msg + 0x14));
  wifi_set_mac(mac_str,0);
  set_ret = wifi_set_mac(mac_str,1);
  if (set_ret != 0) {
    set_result[0] = 1;
  }
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_wifi_mac_set_cmd,set_result,1);
  return;
}



/* ===== UNIT END 00426008_FUN_00426008 ===== */
/* ===== UNIT BEGIN 004260b4_FUN_004260b4 BYTES=1320 SHA256=d9270cde2e83df413141bab68ae7e76f0075378b89fb284c427b2295b261c4bf ===== */
/* 004260b4 module_mon_shooter_detect_cb (was FUN_004260b4) */
void module_mon_shooter_detect_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_004260b4");
void module_mon_shooter_detect_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: shooter_idx selects the shooter; hurt_evt_pkt is the 8-byte power-style hurt event. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int detect_or_mode;
  byte shooter_idx;
  undefined1 detect_out;
  unsigned char __pad16[16]; unsigned char __frame[51];
#define hit_report_byte (*( undefined1 * )( __frame + 0 ))
#define hit_value_bits (*( undefined4 * )( __frame + 1 ))
#define hurt_evt_pkt (*( byte (*)[4] )( __frame + 31 ))
#define hurt_percent_bits (*( undefined4 * )( __frame + 35 ))

  shooter_idx = *(byte *)(event_msg + 9) & 0x1f;
  if (shooter_idx < 3) {
    hit_report_byte = *(undefined1 *)(event_msg + 0xf);
    hit_value_bits = HOST_ENDIAN_FLOAT(*(undefined4 *)(event_msg + 0x10));
    detect_or_mode = Shooter_DetectShoot(shooter_idx,&detect_out);
    if ((detect_or_mode != 0) && (detect_or_mode = RobotState_GetWorkMode(), detect_or_mode != 2)) {
      hurt_evt_pkt[0] = shooter_idx;
      hurt_percent_bits = Shooter_GetHurtPercent(shooter_idx);
      event_publish(&g_shooter_hit_event_publisher,hurt_evt_pkt,8);
    }
  }
  return;
}



/* ===== UNIT END 004260b4_FUN_004260b4 ===== */
/* ===== UNIT BEGIN 0042614c_FUN_0042614c BYTES=1176 SHA256=ae809640f135870d9deffcbad355d612a34cec73526a39c0d43d3f2b6e21879e ===== */
/* 0042614c module_mon_send_robot_info (was FUN_0042614c) */
void module_mon_send_robot_info(undefined4 recv_id,undefined4 recv_version,undefined4 recv_attr) __asm__("FUN_0042614c");
void module_mon_send_robot_info(undefined4 recv_id,undefined4 recv_version,undefined4 recv_attr)

{
  /* wave 2: recv_* are the protocol receiver selector; local packet holds type/id and color. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int robot_color;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[65296];
#define color_pkt (*( undefined4 * )( __frame + 0 ))
#define robot_type_byte (*( undefined1 * )( __frame + 4 ))
#define robot_id_byte (*( undefined1 * )( __frame + 5 ))

  protocol_sendcfg_receiver(sendcfg_ctx,recv_id,recv_version,recv_attr);
  robot_type_byte = sysparam_get_robottype();
  robot_id_byte = sysparam_get_robotid();
  protocol_send_v0(sendcfg_ctx,4,&robot_type_byte,2);
  robot_color = sysparam_get_robotcolor();
  color_pkt = 0;
  if (robot_color == 1) {
    color_pkt = 0xff000000;
  }
  else if (robot_color == 2) {
    color_pkt = 0xff00;
  }
  protocol_send_v0(sendcfg_ctx,5,&color_pkt,4);
  return;
}



/* ===== UNIT END 0042614c_FUN_0042614c ===== */
/* ===== UNIT BEGIN 004261f0_FUN_004261f0 BYTES=1296 SHA256=10dddfc0c89452e3e96b6ddfd43923b010a0af2431cee127ad0c0b5097a6b2f2 ===== */
/* 004261f0 module_mon_apply_work_mode (was FUN_004261f0) */
void module_mon_apply_work_mode(undefined4 work_mode) __asm__("FUN_004261f0");
void module_mon_apply_work_mode(undefined4 work_mode)

{
  /* wave 2: work_mode is applied; scratch variables hold per-shooter limits. */
  int hp_or_shooter_idx;
  undefined4 power_or_heat;
  undefined4 speed_limit;
  undefined4 freq_limit;
  int next_shooter_idx;
  
  hp_or_shooter_idx = GameState_GetCurHP();
  if (0 < hp_or_shooter_idx) {
    enterLiveState();
  }
  RobotState_SetWorkMode(work_mode);
  power_or_heat = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(power_or_heat);
  hp_or_shooter_idx = 0;
  do {
    power_or_heat = RobotCfgTab_GetHeatLimit(hp_or_shooter_idx);
    speed_limit = RobotCfgTab_GetSpeedLimit(hp_or_shooter_idx);
    freq_limit = RobotCfgTab_GetFreqLimit(hp_or_shooter_idx);
    Shooter_CalcInit(hp_or_shooter_idx,power_or_heat,speed_limit,freq_limit);
    power_or_heat = Shooter_GetHeatThreshold(hp_or_shooter_idx);
    power_or_heat = __floatsisf(power_or_heat);
    next_shooter_idx = hp_or_shooter_idx + 1;
    GameState_SetShootHeatThreshold(hp_or_shooter_idx,power_or_heat);
    hp_or_shooter_idx = next_shooter_idx;
  } while (next_shooter_idx != 3);
  module_mon_send_robot_info(0xff,7,0x1f);
  return;
}



/* ===== UNIT END 004261f0_FUN_004261f0 ===== */
/* ===== UNIT BEGIN 004262bc_FUN_004262bc BYTES=1015 SHA256=396d82b085be7e784fd83a019776a5a2a0c58095eae49e17483720f33917f4f5 ===== */
/* 004262bc module_mon_get_robot_type_cb (was FUN_004262bc) */
void module_mon_get_robot_type_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_004262bc");
void module_mon_get_robot_type_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: robot_id_be/module_type_be/robot_color form the cmd 0x2002 robot type reply. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int robot_type;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[8210];
#define robot_id_be (*( undefined4 * )( __frame + 0 ))
#define module_type_be (*( undefined4 * )( __frame + 4 ))
#define robot_color (*( byte * )( __frame + 8 ))

  robot_type = sysparam_get_robottype();
  if (robot_type == 0x80) {
    robot_color = *(byte *)(event_msg + 0x17) & 3;
    module_type_be = *(undefined4 *)(event_msg + 0x13);
    robot_id_be = *(undefined4 *)(event_msg + 0xf);
    protocol_sendcfg_receiver(sendcfg_ctx,0x93,0,0);
    protocol_send_v0(sendcfg_ctx,0x2002,&robot_id_be,9);
  }
  return;
}



/* ===== UNIT END 004262bc_FUN_004262bc ===== */
/* ===== UNIT BEGIN 00426338_FUN_00426338 BYTES=753 SHA256=79a6a698c3b5f1b3c0b49e5ecf67747e368ee96547008ed63c9118af737fe02d ===== */
/* 00426338 mon_forward_cmd_0x2f_cb (was FUN_00426338) */
void mon_forward_cmd_0x2f_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426338");
void mon_forward_cmd_0x2f_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg is forwarded on cmd 0x2f. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  
  if (*(char *)(event_msg + 8) != -0x80) {
    protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
    protocol_sendcfg_version(sendcfg_ctx,1);
    protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
    protocol_send(sendcfg_ctx,0x2f,event_msg + 0xf,
                  (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  }
  return;
}



/* ===== UNIT END 00426338_FUN_00426338 ===== */
/* ===== UNIT BEGIN 004263c0_FUN_004263c0 BYTES=1161 SHA256=9262dbe42d3e91031b1e4f13f3c2a5445e734fb7dfe8b05884e4d627c124eaaa ===== */
/* 004263c0 mon_module_offline_cb (was FUN_004263c0) */
void mon_module_offline_cb(uint module_idx) __asm__("FUN_004263c0");
void mon_module_offline_cb(uint module_idx)

{
  /* wave 2: module_idx selects the offline action; light_channel is passed to light_manager_offline. */
  undefined4 light_channel;
  
  module_idx = module_idx & 0xff;
  if (module_idx < 0x21) {
    module_state_errno_fault_del(module_idx);
    module_state_errno_set(module_idx,0xff);
    if (module_idx == 0xf) {
      camera_offline_process();
      return;
    }
    if (module_idx < 0x10) {
      if (module_idx == 0) {
        light_manager_offline(0);
        light_channel = 1;
        goto LAB_00426488;
      }
      light_channel = 2;
      if (module_idx == 0xe) goto LAB_00426488;
    }
    else {
      if (module_idx == 0x11) {
        power_mgr_init();
        return;
      }
      if (module_idx == 0x20) {
        RobotState_SetWorkMode(1);
        return;
      }
    }
    light_channel = 3;
    if ((module_idx - 1 < 10) || (light_channel = 4, module_idx - 0xb < 3)) {
LAB_00426488:
      light_manager_offline(light_channel);
      return;
    }
  }
  return;
}



/* ===== UNIT END 004263c0_FUN_004263c0 ===== */
/* ===== UNIT BEGIN 004264a8_FUN_004264a8 BYTES=777 SHA256=89d8b80035f42d8061a8815e3a8fc7840e40be91b0f4ac2aa1a60d7267c87680 ===== */
/* 004264a8 mon_power_mgr_data_cb (was FUN_004264a8) */
void mon_power_mgr_data_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_004264a8");
void mon_power_mgr_data_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: hurt_pkt carries the float power hurt percent event. */
  int update_ret;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define hurt_pkt (*( undefined4 (*)[3] )( __frame + 0 ))
  power_mgr_data_update(event_msg + 0xf);
  update_ret = power_mgr_calc_update();
  if ((update_ret != 0) && (update_ret = RobotState_GetWorkMode(), update_ret != 2)) {
    hurt_pkt[0] = Power_GetHurtPercent();
    update_ret = __gtsf2(hurt_pkt[0],0);
    if (0 < update_ret) {
      event_publish(&g_power_hurt_event_publisher,hurt_pkt,4);
    }
  }
  return;
}



/* ===== UNIT END 004264a8_FUN_004264a8 ===== */
/* ===== UNIT BEGIN 0042651c_FUN_0042651c BYTES=1707 SHA256=342952ad7ed1af2ec03b842855d127d2c4a37b8bdad3483da704be74b9caa6b7 ===== */
/* 0042651c mon_version_info_cb (was FUN_0042651c) */
void mon_version_info_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042651c");
void mon_version_info_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: reply holds loader/app versions and the wifi MAC for cmd 0x80. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint version_val;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[65300];
#define loader_version_be (*( uint * )( __frame + 0 ))
#define app_version_be (*( uint * )( __frame + 4 ))
#define mac_buf_word0 (*( undefined4 * )( __frame + 8 ))
#define mac_buf_word1 (*( undefined4 * )( __frame + 12 ))
#define mac_buf_word2 (*( undefined4 * )( __frame + 16 ))
#define mac_buf_word3 (*( undefined4 * )( __frame + 20 ))

  if ((*(byte *)(event_msg + 8) ^ 0x80) < 2) {
    loader_version_be = 0;
    app_version_be = 0;
    mac_buf_word0 = 0;
    mac_buf_word1 = 0;
    mac_buf_word2 = 0;
    mac_buf_word3 = 0;
    version_val = sysparam_get_appver();
    app_version_be = version_val << 0x18 | version_val >> 0x18 | (version_val & 0xff0000) >> 8 | (version_val & 0xff00) << 8;
    version_val = sysparam_get_loaderver();
    loader_version_be = version_val << 0x18 | version_val >> 0x18 | (version_val & 0xff0000) >> 8 | (version_val & 0xff00) << 8;
    mac_buf_word0 = 0xffffffff;
    mac_buf_word1 = 0xffffffff;
    mac_buf_word2 = 0xffffffff;
    wifi_get_mac(&mac_buf_word0);
    protocol_sendcfg_receiver
              (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
               *(byte *)(event_msg + 9) & 0x1f);
    protocol_send_v0(sendcfg_ctx,0x80,&loader_version_be,0x18);
  }
  return;
}



/* ===== UNIT END 0042651c_FUN_0042651c ===== */
/* ===== UNIT BEGIN 00426610_FUN_00426610 BYTES=1292 SHA256=1b74770c3a027d82df43477e918eea3b49d90226be5b119a8166747809f9420a ===== */
/* 00426610 mon_module_online_handler (was FUN_00426610) */
void mon_module_online_handler(uint module_idx,int event_msg) __asm__("FUN_00426610");
void mon_module_online_handler(uint module_idx,int event_msg)

{
  /* wave 2: module_idx selects the online action; light_channel is passed to light_manager_online. */
  undefined4 light_channel;
  
  module_mon_send_robot_info(*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
               *(byte *)(event_msg + 9) & 0x1f);
  if (module_idx == 0xf) {
    camera_online_process();
    return;
  }
  if (module_idx < 0x10) {
    if (module_idx == 0) {
      light_manager_online(0);
      light_channel = 1;
      goto LAB_004266f4;
    }
    light_channel = 2;
    if (module_idx == 0xe) goto LAB_004266f4;
  }
  else {
    if (module_idx == 0x11) {
      mon_power_mgr_switch_current_update();
      light_channel = RobotCfgTab_GetPowerLimit();
      power_mgr_calc_init(light_channel);
      return;
    }
    if (module_idx < 0x11) {
      module_mon_send_kick_out_state(1);
      return;
    }
    if (module_idx == 0x20) {
      return;
    }
  }
  light_channel = 3;
  if ((9 < module_idx - 1) && (light_channel = 4, 2 < module_idx - 0xb)) {
    return;
  }
LAB_004266f4:
  light_manager_online(light_channel);
  return;
}



/* ===== UNIT END 00426610_FUN_00426610 ===== */
/* ===== UNIT BEGIN 00426714_FUN_00426714 BYTES=2711 SHA256=d716139efaabb6168271000379717f95747248f53470adb9ab4db450c4c18ed0 ===== */
/* 00426714 mon_module_state_cb (was FUN_00426714) */
void mon_module_state_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426714");
void mon_module_state_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: module_idx is the normalized module; scratch_buf is reused for log text and local robo info. */
  char module_type_byte;
  int work_or_online;
  byte module_idx_byte;
  uint errno_val;
  uint module_idx;
  unsigned char __pad16[16]; unsigned char __frame[50];
#define scratch_buf (*( char * )( __frame + 0 ))
#define local_robot_byte1 (*( char * )( __frame + 1 ))

  work_or_online = RobotState_GetWorkMode();
  if (((work_or_online != 2) && (*(char *)(event_msg + 8) == -0x80)) &&
     (work_or_online = RobotCfgTab_GetValid(), work_or_online != 0)) {
    module_mon_apply_work_mode(2);
  }
  module_idx_byte = transform_idx_to_module_type(event_msg + 8);
  module_idx = (uint)module_idx_byte;
  if (module_idx_byte < 0x21) {
    RobotState_ModuleStateUpdate(module_idx,*(undefined1 *)(event_msg + 0xf));
    work_or_online = RobotState_ModuleIsOnLine(module_idx);
    if (work_or_online == 0) {
      RobotState_ModuleOnlineAdd(module_idx);
      if (module_idx < 0x21) {
        mon_module_online_handler(module_idx,event_msg);
      }
    }
    else if ((*(char *)(event_msg + 4) == -1) && (*(char *)(event_msg + 5) == -1)) {
      module_mon_send_robot_info(*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
                   *(byte *)(event_msg + 9) & 0x1f);
    }
    RobotState_ModuleCntSet(module_idx,0x32);
    work_or_online = camera_get_version();
    module_type_byte = *(char *)(event_msg + 8);
    if (((work_or_online == 0) && (module_type_byte == '\x06')) || (module_type_byte == -0x80)) {
      *(undefined1 *)(event_msg + 0xf) = 0;
    }
    if ((module_type_byte == '\x0e') && (*(char *)(event_msg + 0xf) == -0x50)) {
      *(undefined1 *)(event_msg + 0xf) = 0;
    }
    errno_val = (uint)*(byte *)(event_msg + 0xf);
    if (errno_val - 1 < 0x4f) {
      sprintf(&scratch_buf,"module_idx:%d errno:%d",module_idx,errno_val);
      debug_log(4,&scratch_buf);
    }
    else {
      module_state_errno_set(module_idx,errno_val);
      if (*(char *)(event_msg + 0xf) == '\0') {
        module_state_errno_fault_del(module_idx);
      }
      else {
        module_state_errno_fault_add();
      }
    }
    if (((*(char *)(event_msg + 8) == '\x0e') && ((*(byte *)(event_msg + 9) & 0xe0) == 0x20)) &&
       (((protocol_get_local_robo_info(&scratch_buf), *(char *)(event_msg + 4) != scratch_buf ||
         (*(char *)(event_msg + 5) != local_robot_byte1)) && (module_idx < 0x21)))) {
      mon_module_online_handler(module_idx,event_msg);
    }
  }
  return;
}



/* ===== UNIT END 00426714_FUN_00426714 ===== */
/* ===== UNIT BEGIN 0042692c_thread_module_mon_init BYTES=253 SHA256=5f056cd17c517503f20f35c4ad769832ea81649ac5f09ed60656d6d4986b5689 ===== */
/* 0042692c thread_module_mon_init */

undefined4 thread_module_mon_init(void)

{
  dbgv("pcreate",(unsigned)(module_mon_thread)), pthread_create((pthread_t *)&g_module_mon_thread_id,(pthread_attr_t *)0x0,module_mon_thread,(void *)0x0);
  return 0;
}



/* ===== UNIT END 0042692c_thread_module_mon_init ===== */
/* ===== UNIT BEGIN 00426c08_FUN_00426c08 BYTES=922 SHA256=a080f52796c7ae6f364c9bf9411563d12534b38b8d7ba4d0b940af7568a9fb3e ===== */
/* 00426c08 mon_game_start_cb (was FUN_00426c08) */
void mon_game_start_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426c08");
void mon_game_start_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: area holds RobotState_GetArea(); event_msg is the game-start message. */
  int area;
  
  if ((*(char *)(event_msg + 0x20) != '\0') && (g_kick_out_mode_active == '\0')) {
    g_kick_out_mode_active = '\x01';
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    prepare_work_mode(1);
  }
  area = RobotState_GetArea();
  if ((((area == 1) && ((*(byte *)(event_msg + 9) & 0xe0) == 0x20)) &&
      (*(char *)(event_msg + 0x21) == '\x03')) &&
     (g_module_mon_event_count = g_module_mon_event_count + 1, g_module_mon_event_count == 0x32)) {
    module_mon_send_kick_out_state(1);
    g_module_mon_event_count = 0;
  }
  return;
}



/* ===== UNIT END 00426c08_FUN_00426c08 ===== */
/* ===== UNIT BEGIN 00426cd4_FUN_00426cd4 BYTES=4373 SHA256=da832afd216bf5f74e34b44e4398c0e42bc70212906000bc9212d51ebd22ab05 ===== */
/* 00426cd4 mon_game_status_cb (was FUN_00426cd4) */
void mon_game_status_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426cd4");
void mon_game_status_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: target_work_mode is passed to prepare_work_mode after the status mapping. */
  char game_status_a;
  char game_status_b;
  int area_or_mode;
  undefined4 target_work_mode;
  
  if (*(char *)(event_msg + 0xf) != '\x02') goto switchD_00426d24_default;
  switch(*(char *)(event_msg + 0x11) + -1) {
  case '\0':
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    target_work_mode = 1;
    break;
  case '\x01':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 2;
    if (area_or_mode == 2) {
      area_or_mode = RobotState_GetWorkMode(2);
      target_work_mode = 2;
joined_r0x00426d7c:
      if (area_or_mode != 1) goto switchD_00426d24_default;
    }
    break;
  case '\x02':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 4;
    if (area_or_mode == 4) {
      area_or_mode = RobotState_GetWorkMode(4);
      target_work_mode = 4;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x03':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 5;
    if (area_or_mode == 5) {
      area_or_mode = RobotState_GetWorkMode(5);
      target_work_mode = 5;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x04':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 3;
    if (area_or_mode == 3) {
      area_or_mode = RobotState_GetWorkMode(3);
      target_work_mode = 3;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x05':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 6;
    if (area_or_mode == 6) {
      area_or_mode = RobotState_GetWorkMode(6);
      target_work_mode = 6;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x06':
    if (*(char *)(event_msg + 0x12) == '\0') {
      mon_camera_force_set_channel(0xb);
      event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
      g_kick_out_mode_active = 1;
      event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
      target_work_mode = 4;
      break;
    }
  default:
    goto switchD_00426d24_default;
  }
  prepare_work_mode(target_work_mode);
switchD_00426d24_default:
  if ((byte)(*(char *)(event_msg + 0xf) - 1U) < 2) {
    game_status_a = *(char *)(event_msg + 0x11);
    if ((game_status_a == -0x33) || (game_status_b = *(char *)(event_msg + 0x13), game_status_b == -0x33)) {
      area_or_mode = RobotState_GetArea();
      target_work_mode = 3;
      if (area_or_mode != 3) goto LAB_00427030;
      area_or_mode = RobotState_GetWorkMode(3);
      target_work_mode = 3;
    }
    else if ((game_status_a == -0x32) || (game_status_b == -0x32)) {
      area_or_mode = RobotState_GetArea();
      target_work_mode = 6;
      if (area_or_mode != 6) goto LAB_00427030;
      area_or_mode = RobotState_GetWorkMode(6);
      target_work_mode = 6;
    }
    else if ((game_status_a == -0x36) || (game_status_b == -0x36)) {
      area_or_mode = RobotState_GetArea();
      target_work_mode = 2;
      if (area_or_mode != 2) goto LAB_00427030;
      area_or_mode = RobotState_GetWorkMode(2);
      target_work_mode = 2;
    }
    else {
      if ((game_status_a == -0x37) || (game_status_b == -0x37)) {
        event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
        g_kick_out_mode_active = 1;
        event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
        target_work_mode = 1;
        goto LAB_00427030;
      }
      if ((game_status_a == -0x34) || (game_status_b == -0x34)) {
        area_or_mode = RobotState_GetArea();
        target_work_mode = 5;
        if (area_or_mode != 5) goto LAB_00427030;
        area_or_mode = RobotState_GetWorkMode(5);
        target_work_mode = 5;
      }
      else {
        if ((game_status_a != -0x35) && (game_status_b != -0x35)) {
          return;
        }
        area_or_mode = RobotState_GetArea();
        target_work_mode = 4;
        if (area_or_mode != 4) goto LAB_00427030;
        area_or_mode = RobotState_GetWorkMode(4);
        target_work_mode = 4;
      }
    }
    if (area_or_mode == 1) {
LAB_00427030:
      prepare_work_mode(target_work_mode);
      return;
    }
  }
  return;
}



/* ===== UNIT END 00426cd4_FUN_00426cd4 ===== */
/* ===== UNIT BEGIN 00427188_FUN_00427188 BYTES=11611 SHA256=a08c10ed349b25e7603eed1b9d85b108e0b2b09f09d45ee7b21574baa27897b4 ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 00427188 FUN_00427188 */

void module_mon_thread(void) __asm__("FUN_00427188");
void module_mon_thread(void)

{
  /* wave 2: pkt_buf/report_pkt are reusable protocol buffers; loop counters drive the periodic handlers. */
  /* wave 2: stack buffers and split packet fields renamed. */
  ushort remain_time_saved;
  unsigned m_slot=0,m_ra0=0;
  undefined4 scratch_u32;
  undefined4 scratch_u32_b;
  uint shooter_idx;
  short_u *p_health_cfg;
  int scratch_i;
  undefined4 freq_limit;
  undefined1 alive_state;
  uint recv_attr;
  int next_idx_or_max;
  ushort countdown_tick;
  short module_loop_cnt;
  short armor_loop_cnt;
  short camera_loop_cnt;
  short power_loop_cnt;
  unsigned char __pad16[16]; unsigned char __frame[8465];
  { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv)); m_slot=spv+932; m_ra0=*(volatile unsigned*)m_slot; if (!rm_quiet) dbgv("mon_ra0",m_ra0); }
#define pkt_buf (*( undefined1 * )( __frame + 0 ))
#define hurt_heat_cd_byte (*( undefined1 * )( __frame + 1 ))
#define hurt_percent_bits (*( undefined4 * )( __frame + 4 ))
#define report_pkt (*( undefined1 * )( __frame + 256 ))
#define speed_threshold_bits (*( uint * )( __frame + 264 ))
#define hp_raw (*( int_u * )( __frame + 288 ))

  ushort report_remain_be;
  uint report_heat_word;
  char hp_percent_byte;

  undefined1 time_snap [8];

  armon_mon_init();
  event_publisher_init(&g_power_hurt_event_publisher,0x20000001,4);
  event_publisher_init(&g_shooter_hit_event_publisher,0x20000002,8);
  event_subscriber_init(&g_module_mon_event_subscriber,0);
  event_subscribe(&g_module_mon_event_subscriber,0x1500,0x12,0x40,mon_module_state_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x80,0x29,0x10,mon_version_info_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1000,0x1a,0x10,module_mon_get_robot_type_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1600,0x19,8,mon_game_status_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1700,0x25,3,mon_game_start_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1200,0x26,0x10,module_mon_shooter_detect_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x24,0x55,0x10,mon_module_state_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1805,0x41,0x40,mon_power_mgr_data_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1803,0x14,8,mon_power_mgr_switch_current_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1303,0x12,8,mon_camera_country_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1301,0x14,8,mon_camera_get_channel_2018_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1305,0x12,8,mon_camera_get_channel_2019_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1807,0x22,0x40,armor_acq_id);
  event_subscribe(&g_module_mon_event_subscriber,0x1010,0x1d,0x40,armor_get_cpuid_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x20000003,4,1,ir_cmd_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1401,0x17,2,module_mon_set_wifi_mac_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1404,0x17,2,module_mon_get_wifi_mac_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1406,0x15,2,module_mon_set_country_code_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1407,0x15,2,module_mon_get_country_code_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x140e,0x21,2,module_mon_get_rootfs_version_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x2f,0x111,0x20,mon_forward_cmd_0x2f_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1018,0x1d,0x10,armor_get_cfg_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x1019,0x12,0x10,armor_req_cfg_handler);
  event_subscribe(&g_module_mon_event_subscriber,0x32,0x12,8,module_mon_get_mark_timestamp_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x31,0x26,8,module_mon_set_mark_timestamp_cb);
  event_subscribe(&g_module_mon_event_subscriber,0x1419,0x50,2,module_mon_update_vtm_tab_cb);
  debug_log_severit_set(4);
  scratch_u32 = sysparam_get_robottype();
  scratch_u32_b = sysparam_get_robotid();
  shooter_idx = sysparam_get_appver();
  debug_log_init(scratch_u32,scratch_u32_b,1,0,0,0x10001,
                 shooter_idx << 0x18 | shooter_idx >> 0x18 | shooter_idx >> 8 & 0xff00 | (shooter_idx & 0xff00) << 8);
  RobotState_SetWorkMode(0);
  scratch_u32 = sysparam_get_robottype();
  RobotCfgTab_Load(scratch_u32);
  scratch_u32 = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(scratch_u32);
  p_health_cfg = (short_u *)RobotCfgTab_GetHealthCalc();
  GameState_SetCurHP((int)*p_health_cfg);
  scratch_i = RobotCfgTab_GetHealthCalc();
  GameState_SetMaxHP((int)*(short_u *)(scratch_i + 2));
  GameState_SetLevel(1);
  module_mon_send_robot_info(0xff,7,0x1f);
  scratch_u32 = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(scratch_u32);
  scratch_i = 0;
  do {
    scratch_u32 = RobotCfgTab_GetHeatLimit(scratch_i);
    scratch_u32_b = RobotCfgTab_GetSpeedLimit(scratch_i);
    freq_limit = RobotCfgTab_GetFreqLimit(scratch_i);
    Shooter_CalcInit(scratch_i,scratch_u32,scratch_u32_b,freq_limit);
    scratch_u32 = Shooter_GetHeatThreshold(scratch_i);
    scratch_u32 = __floatsisf(scratch_u32);
    next_idx_or_max = scratch_i + 1;
    GameState_SetShootHeatThreshold(scratch_i,scratch_u32);
    scratch_i = next_idx_or_max;
  } while (next_idx_or_max != 3);
  power_loop_cnt = 2;
  camera_loop_cnt = 5;
  armor_loop_cnt = 5;
  module_loop_cnt = 10;
  countdown_tick = 100;
  get_systemtime(1,time_snap);
  do {
    event_msg_process(&g_module_mon_event_subscriber);
    if (countdown_tick < 2) {
      if (countdown_tick == 1) {
        scratch_i = sysparam_get_fun_en(0);
        if (scratch_i == 0) {
          scratch_i = RobotState_GetArea();
          if ((scratch_i != 0) || (scratch_i = RobotState_GetWorkMode(), scratch_i != 0)) goto LAB_00427728;
          prepare_work_mode(7);
        }
        else {
          enter_offline_mode();
        }
      }
      countdown_tick = 0;
    }
    else {
      countdown_tick = countdown_tick - 1;
    }
LAB_00427728:
    scratch_u32 = Shooter_GetHeat(0);
    scratch_u32_b = Shooter_GetHeat(1);
    scratch_u32 = __addsf3(scratch_u32,scratch_u32_b);
    scratch_u32_b = Shooter_GetHeat(2);
    scratch_u32 = __addsf3(scratch_u32,scratch_u32_b);
    scratch_i = __gtsf2(scratch_u32,0);
    shooter_idx = 0;
    if (0 < scratch_i) {
      do {
        scratch_u32 = Shooter_GetHeat(shooter_idx);
        scratch_i = __gtsf2(scratch_u32,0);
        if (0 < scratch_i) {
          scratch_i = GameState_GetMaxHP();
          if (scratch_i < 1) {
LAB_00427868:
            scratch_u32 = 0;
          }
          else {
            hp_raw = GameState_GetCurHP(shooter_idx);
            scratch_i = GameState_GetMaxHP();
            if (scratch_i == 0) {
              trap(0x1c00);
            }
            if ((0x13 < ((hp_raw * 100) / scratch_i & 0xffU)) ||
               (scratch_i = sysparam_get_robottype(shooter_idx), scratch_i != 1)) goto LAB_00427868;
            scratch_u32 = 1;
          }
          scratch_i = Shooter_HeatCD(shooter_idx,scratch_u32);
          if ((scratch_i != 0) && (hp_raw = scratch_i, scratch_i = RobotState_GetWorkMode(), scratch_i == 1)) {
            hurt_heat_cd_byte = (undefined1)hp_raw;
            pkt_buf = (undefined1)shooter_idx;
            hurt_percent_bits = Shooter_GetHurtPercent(shooter_idx);
            event_publish(&g_shooter_hit_event_publisher,&pkt_buf,8);
          }
          scratch_u32 = Shooter_GetHeat(shooter_idx);
          RobotState_SetShootHeat(shooter_idx,scratch_u32);
          scratch_i = RobotState_GetWorkMode();
          if (scratch_i == 1) {
            scratch_u32 = Shooter_GetHeat(shooter_idx);
            GameState_SetShootHeat(shooter_idx,scratch_u32);
            scratch_u32 = GameState_GetShootHeat(shooter_idx);
            scratch_u32 = HOST_ENDIAN_FLOAT(scratch_u32);
            report_pkt = (undefined1)((uint)scratch_u32 >> 0x18);
            report_remain_be = (ushort)((uint)scratch_u32 >> 8);
            report_heat_word._0_1_ = (undefined1)scratch_u32;
            scratch_u32 = GameState_GetShootHeatThreshold(shooter_idx);
            scratch_u32 = HOST_ENDIAN_FLOAT(scratch_u32);
            report_heat_word._1_3_ = (undefined3)((uint)scratch_u32 >> 8);
            hp_percent_byte = (char)scratch_u32;
            scratch_u32 = Shooter_GetSpeedThreshold(shooter_idx);
            speed_threshold_bits = HOST_ENDIAN_FLOAT(scratch_u32);
            if ((shooter_idx & 0xff) == 1) {
              scratch_u32 = 1;
              recv_attr = 1;
LAB_00427934:
              protocol_sendcfg_receiver(&pkt_buf,3,scratch_u32,recv_attr);
            }
            else if ((shooter_idx & 0xfd) == 0) {
              scratch_u32 = 0;
              recv_attr = shooter_idx;
              goto LAB_00427934;
            }
            protocol_send_v0(&pkt_buf,0x1202,&report_pkt,0xc);
          }
        }
        shooter_idx = shooter_idx + 1;
      } while (shooter_idx != 3);
    }
    scratch_i = sysparam_get_robottype();
    if (scratch_i == 0x80) {
      report_pkt = GameState_GetProgress();
      scratch_i = GameState_GetMaxHP();
      if (scratch_i < 1) {
        hp_percent_byte = 'd';
      }
      else {
        scratch_i = GameState_GetCurHP();
        next_idx_or_max = GameState_GetMaxHP();
        if (next_idx_or_max == 0) {
          trap(0x1c00);
        }
        hp_percent_byte = (char)((scratch_i * 100) / next_idx_or_max);
      }
      if ((hp_percent_byte == '\0') && (scratch_i = GameState_GetCurHP(), 0 < scratch_i)) {
        hp_percent_byte = '\x01';
      }
      scratch_i = GameState_GetRemainTime();
      remain_time_saved = report_remain_be;
      report_remain_be = (ushort)((uint)scratch_i >> 8) | (ushort)(scratch_i << 8);
      shooter_idx = CONCAT31(CONCAT12(report_pkt,remain_time_saved),report_heat_word._0_1_) & 0xff0000ff;
      report_pkt = (undefined1)(shooter_idx >> 0x18);
      report_heat_word._0_1_ = (undefined1)shooter_idx;
      shooter_idx = GameState_GetUtcTime();
      report_heat_word = shooter_idx << 0x18 | shooter_idx >> 0x18 | shooter_idx >> 8 & 0xff00 | (shooter_idx & 0xff00) << 8;
      alive_state = GameState_GetAliveState();
      speed_threshold_bits = CONCAT13(alive_state,speed_threshold_bits._1_3_) & 0x1ffffff;
      protocol_sendcfg_receiver(&pkt_buf,0x93,0,0);
      protocol_send_v0(&pkt_buf,0x2001,&report_pkt,0xb);
    }
    if (armor_loop_cnt == 0) {
      armor_loop_cnt = 5;
      armor_loop_handler();
    }
    else {
      armor_loop_cnt = armor_loop_cnt + -1;
    }
    if (camera_loop_cnt == 0) {
      camera_loop_cnt = 5;
      camera_loop_handle();
    }
    else {
      camera_loop_cnt = camera_loop_cnt + -1;
    }
    if (power_loop_cnt == 0) {
      power_loop_cnt = 2;
      power_mgr_loop();
    }
    else {
      power_loop_cnt = power_loop_cnt + -1;
    }
    if (module_loop_cnt == 0) {
      module_loop_cnt = 10;
      module_state_errno_self_loop();
    }
    else {
      module_loop_cnt = module_loop_cnt + -1;
    }
    if ((g_robot_cfg_send_pending._0_1_ != '\0') && (scratch_i = RobotCfgTab_GetValid(), scratch_i != 0)) {
      memset(&pkt_buf,0,0x100);
      protocol_sendcfg_receiver(&report_pkt,0xff,7,0x1f);
      protocol_sendcfg_version(&report_pkt,1);
      protocol_sendcfg_attr(&report_pkt,1,0,0,0);
      protocol_send(&report_pkt,0x2f,&pkt_buf,0x100);
      g_robot_cfg_send_pending._0_1_ = '\0';
    }
    RobotState_ModuleOfflineCntDec(mon_module_offline_cb);
    sleepms_until(1,time_snap,100);
  } while( true );
}



/* ===== UNIT END 00427188_FUN_00427188 ===== */
/* ===== UNIT BEGIN 00427e90_FUN_00427e90 BYTES=196 SHA256=5706357338d7a97767be47fcf0a7c435f46a6de465b259d2625c46fcfd81b2a3 ===== */
/* 00427e90 server_if_timer_cb (was FUN_00427e90) */
void server_if_timer_cb(void) __asm__("FUN_00427e90");
void server_if_timer_cb(void)

{
  g_com_server_if_fd = g_com_svrsock_fd;
  return;
}



/* ===== UNIT END 00427e90_FUN_00427e90 ===== */
/* ===== UNIT BEGIN 00427efc_server_if_init BYTES=432 SHA256=55bb5479dbe15620603ba4d9e382e61c00c9b7db482fe64245e8a26cf2b8baef ===== */
/* 00427efc server_if_init */

undefined4 server_if_init(void)

{
  /* wave 2: init_ret is the function result (0/-1). */
  undefined4 init_ret;
  
  g_com_server_if_fd = g_com_svrsock_fd;
  g_com_server_if_timer = stimer_creat("server_if",0x5dc,0,0,server_if_timer_cb);
  if (g_com_server_if_timer == 0) {
    init_ret = 0xffffffff;
  }
  else {
    stimer_stop(g_com_server_if_timer);
    init_ret = 0;
  }
  return init_ret;
}



/* ===== UNIT END 00427efc_server_if_init ===== */
/* ===== UNIT BEGIN 00427f68_server_if_tmp BYTES=198 SHA256=98a8ef62e6647b008150804e32d7e09f7dbb3eacef884a139e6f289b38c60d6f ===== */
/* 00427f68 server_if_tmp */

void server_if_tmp(void)

{
  if (g_com_server_if_fd != g_com_usb_fd) {
    g_com_server_if_fd = g_com_usb_fd;
  }
  stimer_reset(g_com_server_if_timer);
  return;
}



/* ===== UNIT END 00427f68_server_if_tmp ===== */
/* ===== UNIT BEGIN 00427f98_server_if_get BYTES=97 SHA256=6b27239eeb23d1c5dd4bcfa0838160393c375ad5a34ba5ee365089801e98e831 ===== */
/* 00427f98 server_if_get */

undefined4 server_if_get(void)

{
  return g_com_server_if_fd;
}



/* ===== UNIT END 00427f98_server_if_get ===== */
/* ===== UNIT BEGIN 00429b08_thread_protocol_init BYTES=550 SHA256=5b96884a20ae9c7d9c57780a0ef98880eadc1f9fe6579cfccc76255272b210bd ===== */
/* 00429b08 thread_protocol_init */

undefined4 thread_protocol_init(void)

{
  pro_cmd_reg_init();
  protocol_user_init();
  com_uart1_init();
  com_usb_init();
  com_svrsock_init();
  com_svrsock_rmtool_init();
  com_ipc_init();
  dbgv("pcreate",(unsigned)(rcv_unpack_thread)), pthread_create((pthread_t *)&g_protocol_rcv_thread_id,(pthread_attr_t *)0x0,rcv_unpack_thread,(void *)0x0);
  dbgv("pcreate",(unsigned)(send_thread)), pthread_create((pthread_t *)&g_protocol_send_thread_id,(pthread_attr_t *)0x0,send_thread,(void *)0x0);
  return 0;
}



/* ===== UNIT END 00429b08_thread_protocol_init ===== */
/* ===== UNIT BEGIN 0042a6b4_thread_rm_autotest_init BYTES=255 SHA256=4d9174a4481dbcc288849298c96cd60311d1ad19c372882009f412ae1ecc1464 ===== */
/* 0042a6b4 thread_rm_autotest_init */

undefined4 thread_rm_autotest_init(void)

{
  dbgv("pcreate",(unsigned)(rm_autotest_thread)), pthread_create((pthread_t *)&g_autotest_thread_id,(pthread_attr_t *)0x0,rm_autotest_thread,(void *)0x0);
  return 0;
}



/* ===== UNIT END 0042a6b4_thread_rm_autotest_init ===== */
/* ===== UNIT BEGIN 0042a728_FUN_0042a728 BYTES=1062 SHA256=adb08bee9366b65e1352c442dafef679007082ecdf42a44e976b40a90a4685a3 ===== */
/* 0042a728 server_test_config_cb (was FUN_0042a728) */
#define k_link_test_max_payload 0x200
void server_test_config_cb(undefined4 unused,int pkt) __asm__("FUN_0042a728");
void server_test_config_cb(undefined4 unused,int pkt)

{
  uint be32;
  
  memset(&g_link_test_report_pkt,0,0x21c);
  be32 = *(uint *)(pkt + 0x13);
  g_link_test_countdown_ms = be32 << 0x18 | be32 >> 0x18 | (be32 & 0xff0000) >> 8 | (be32 & 0xff00) << 8;
  be32 = *(uint *)(pkt + 0xf);
  g_link_test_report_interval_ms = be32 << 0x18 | be32 >> 0x18 | (be32 & 0xff0000) >> 8 | (be32 & 0xff00) << 8;
  g_link_test_send_len = (uint)(*(ushort *)(pkt + 0x17) >> 8) |
                 ((int)(short)*(ushort *)(pkt + 0x17) & 0xffU) << 8;
  g_link_test_payload_len_cfg = g_link_test_send_len;
  g_link_test_report_cnt = g_link_test_countdown_ms;
  g_link_test_interval_ms = g_link_test_report_interval_ms;
  if (k_link_test_max_payload < g_link_test_send_len) {
    g_link_test_send_len = k_link_test_max_payload;
  }
  g_link_test_idle_flag = 0;
  g_link_test_last_seq = 0xffffffff;
  return;
}



/* ===== UNIT END 0042a728_FUN_0042a728 ===== */
/* ===== UNIT BEGIN 0042a840_FUN_0042a840 BYTES=610 SHA256=786b0ccafe04e09082ad079ead5bc89c6dee058c740bcadd2028e432b2ec52cf ===== */
/* 0042a840 server_test_cmd_0x102_cb (was FUN_0042a840) */
#define k_server_test_cmd 0x102
void server_test_cmd_0x102_cb(undefined4 unused,int pkt) __asm__("FUN_0042a840");
void server_test_cmd_0x102_cb(undefined4 unused,int pkt)

{
  undefined1 cfg [24];
  
  protocol_sendcfg_receiver
            (cfg,*(undefined1 *)(pkt + 8),*(byte *)(pkt + 9) >> 5,
             *(byte *)(pkt + 9) & 0x1f);
  protocol_sendcfg_version(cfg,1);
  protocol_sendcfg_attr(cfg,2,500,1,0);
  protocol_send(cfg,k_server_test_cmd,pkt + 0xf,
                (uint)*(byte *)(pkt + 2) | (*(byte *)(pkt + 1) & 0xf) << 8);
  return;
}



/* ===== UNIT END 0042a840_FUN_0042a840 ===== */
/* ===== UNIT BEGIN 0042a8c0_FUN_0042a8c0 BYTES=3465 SHA256=764448a4f047e3d44fcfe3faf75affc9e495381e727630e051c405caf32921f6 ===== */
/* 0042a8c0 server_test_cmd_0x1414_cb (was FUN_0042a8c0) */
#define k_server_test_reply_size 0x2c
#define k_server_test_cmd 0x1414
void server_test_cmd_0x1414_cb(undefined4 unused,int pkt) __asm__("FUN_0042a8c0");
void server_test_cmd_0x1414_cb(undefined4 unused,int pkt)

{
  uint cmd_word;
  int fun_en;
  char *ssid;
  undefined4 fun_en_ret;
  unsigned char __pad16[16]; unsigned char __frame[5156];
#define reply_cmd (*( undefined4 * )( __frame + 0 ))
#define reply_b0 (*( undefined1 * )( __frame + 4 ))
#define reply_b1 (*( undefined1 * )( __frame + 5 ))
#define reply_b2 (*( undefined1 * )( __frame + 6 ))
#define reply_b3 (*( undefined1 * )( __frame + 7 ))

  char ssid_buf [36];
  undefined1 cfg [28];
  
  cmd_word = *(uint *)(pkt + 0xf);
  switch(cmd_word << 0x18 | cmd_word >> 0x18 | cmd_word >> 8 & 0xff00 | (cmd_word & 0xff00) << 8) {
  case 0:
    system("reboot");
    break;
  case 1:
                    /* WARNING: Subroutine does not return */
    exit(0);
  case 2:
    if (*(char *)(pkt + 0x13) != '\0') {
      sysparam_set_robotid();
    }
    if (*(char *)(pkt + 0x14) != '\0') {
      sysparam_set_robottype();
    }
    camera_update_channel();
    sysparam_save();
    break;
  case 3:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x3000000;
    reply_b0 = sysparam_get_robotid();
    reply_b1 = sysparam_get_robottype();
    goto LAB_0042ab28;
  case 4:
    fun_en = sysparam_get_fun_en(0);
    if ((fun_en == 0) && (*(char *)(pkt + 0x13) != '\0')) {
      sysparam_set_fun_en();
      enter_offline_mode();
    }
    else {
      fun_en = sysparam_get_fun_en(0);
      if ((fun_en != 0) && (*(char *)(pkt + 0x13) == '\0')) {
        sysparam_set_fun_en(0,0);
      }
    }
    break;
  case 5:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x5000000;
    reply_b0 = sysparam_get_fun_en(0);
    goto LAB_0042ab28;
  case 6:
    sysparam_set_remember_ssid("kamin_test_ap");
    prepare_work_mode(7);
    break;
  case 7:
    wifi_scan_ssid_test_set(*(undefined1 *)(pkt + 0x13));
    break;
  case 8:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x8000000;
    reply_b0 = WIFI_GetScanStatus();
    reply_b1 = WIFI_GetCurSignal();
    reply_b2 = WIFI_GetCurRssi();
    reply_b3 = WIFI_GetCurConnSsidType();
    ssid = (char *)WIFI_GetCurSsid();
    strncpy(ssid_buf,ssid,0x20);
    goto LAB_0042ab28;
  case 9:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x9000000;
    get_key_raw_value(&reply_b0,&reply_b1,&reply_b2,&reply_b3);
    goto LAB_0042ab28;
  case 10:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0xa000000;
    reply_b0 = get_ir_code_verify();
LAB_0042ab28:
    protocol_sendcfg_receiver
              (cfg,*(undefined1 *)(pkt + 8),*(byte *)(pkt + 9) >> 5,
               *(byte *)(pkt + 9) & 0x1f);
    protocol_sendcfg_version(cfg,1);
    protocol_sendcfg_attr(cfg,2,500,1,0);
    protocol_send(cfg,k_server_test_cmd,&reply_cmd,k_server_test_reply_size);
    break;
  case 0xb:
    oled_clear(*(undefined1 *)(pkt + 0x13));
    oled_refresh();
    break;
  case 0xc:
    set_serverport(*(undefined1 *)(pkt + 0x13));
    break;
  case 0xd:
    if ((*(byte *)(pkt + 0x13) < 2) &&
       (cmd_word = sysparam_get_fun_en(2), *(byte *)(pkt + 0x13) != cmd_word)) {
      sysparam_set_fun_en(2,0);
      sysparam_save();
      fun_en_ret = sysparam_get_fun_en(2);
      language_update(fun_en_ret);
    }
  }
  return;
}



/* ===== UNIT END 0042a8c0_FUN_0042a8c0 ===== */
/* ===== UNIT BEGIN 0042ac10_FUN_0042ac10 BYTES=742 SHA256=d0aab2fe6f34898c6d291b373b28c6b0bdce3ac1a08995209d8dbb3d5e33f24c ===== */
/* 0042ac10 server_test_cmd_0x101_cb (was FUN_0042ac10) */
#define k_server_test_cmd 0x101
void server_test_cmd_0x101_cb(undefined4 unused,int pkt) __asm__("FUN_0042ac10");
void server_test_cmd_0x101_cb(undefined4 unused,int pkt)

{
  undefined1 cfg [24];
  
  protocol_sendcfg_receiver
            (cfg,*(undefined1 *)(pkt + 8),*(byte *)(pkt + 9) >> 5,
             *(byte *)(pkt + 9) & 0x1f);
  protocol_sendcfg_version(cfg,1);
  protocol_sendcfg_attr(cfg,5,1000,1,0);
  protocol_sendcfg_hook(cfg,ServerTestDownlinkRetryHook);
  protocol_sendcfg_ack_callback(cfg,ServerTestDownlinkRetryAckCallBack);
  protocol_send(cfg,k_server_test_cmd,pkt + 0xf,
                (uint)*(byte *)(pkt + 2) | (*(byte *)(pkt + 1) & 0xf) << 8);
  return;
}



/* ===== UNIT END 0042ac10_FUN_0042ac10 ===== */
/* ===== UNIT BEGIN 0042acb0_FUN_0042acb0 BYTES=2967 SHA256=5a09768657a29051092ec30708a0c5c896ef38421ce4a41bd65b1e3acb9f0799 ===== */
/* 0042acb0 server_test_stats_record_cb (was FUN_0042acb0) */
void server_test_stats_record_cb(undefined4 unused,int pkt) __asm__("FUN_0042acb0");
void server_test_stats_record_cb(undefined4 unused,int pkt)

{
  undefined **p_next;
  undefined4 *record;
  undefined4 *p_next_record;
  undefined **p_node;
  byte module_type;
  short now_short;
  char *alloc_err_msg;
  undefined **p_cur_node;
  
  /* p_node walks the per-module list (node fields: next, prev, payload) and
     each received sample becomes a 16-byte record linked after p_next_record. */
  if (((*(byte *)(pkt + 0x2a) == 0) && (*(char *)(pkt + 0x28) == '\0')) &&
     (*(char *)(pkt + 0x29) == '\0')) {
    return;
  }
  p_cur_node = *(undefined ***)p_link_test_module_list;
  p_node = (undefined **)p_link_test_module_list;
  while (p_next = p_cur_node, p_node != &p_link_test_module_list) {
    if (((((uint)p_node[4] >> 0x10 & 0x1f) == (uint)*(byte *)(pkt + 0x2a)) &&
        (*(char *)(p_node + 4) == *(char *)(pkt + 0x28))) &&
       (p_cur_node = p_node + 2, ((uint)p_node[4] >> 0x15 & 7) == (uint)*(byte *)(pkt + 0x29)))
    goto LAB_0042adc4;
    p_cur_node = (undefined **)*p_next;
    p_node = p_next;
  }
  p_node = (undefined **)heap_malloc(0x18);
  if (p_node == (undefined **)0x0) {
    alloc_err_msg = "@@ malloc fail 1\r\n";
  }
  else {
    memset(p_node,0,0x18);
    module_type = *(byte *)(pkt + 0x2a) & 0x1f;
    *(byte *)((int)p_node + 0x11) = *(byte *)((int)p_node + 0x11) & 0xe0 | module_type;
    *(undefined1 *)(p_node + 4) = *(undefined1 *)(pkt + 0x28);
    p_cur_node = p_node + 2;
    *(byte *)((int)p_node + 0x11) = module_type | *(char *)(pkt + 0x29) << 5;
    p_node[2] = (undefined *)p_cur_node;
    p_node[3] = (undefined *)p_cur_node;
    *(undefined ***)(p_link_test_module_list + 4) = p_node;
    *p_node = p_link_test_module_list;
    p_node[1] = (undefined *)&p_link_test_module_list;
    p_link_test_module_list = (undefined *)p_node;
LAB_0042adc4:
    record = (undefined4 *)heap_malloc(0x10);
    if (record != (undefined4 *)0x0) {
      memset(record,0,0x10);
      *(short_u *)(record + 2) = (short)*(undefined4 *)(pkt + 0xf);
      get_systemtime_64ms(1);
      *(short_u *)((int)record + 10) = now_short - (short)*(undefined4 *)(pkt + 0x19);
      *(ushort *)(record + 3) =
           ((ushort)(byte)((uint)*(undefined4 *)(pkt + 0x21) >> 0x18) |
           (ushort)((uint)*(undefined4 *)(pkt + 0x21) >> 8) & 0xff00) -
           ((ushort)(byte)((uint)*(undefined4 *)(pkt + 0x1d) >> 0x18) |
           (ushort)((uint)*(undefined4 *)(pkt + 0x1d) >> 8) & 0xff00);
      p_next_record = (undefined4 *)p_cur_node[1];
      p_cur_node[1] = (undefined *)record;
      *record = p_cur_node;
      record[1] = p_next_record;
      *p_next_record = record;
      p_node[5] = p_node[5] + 1;
      return;
    }
    alloc_err_msg = "@@ malloc fail 2\r\n";
  }
  debug_log(4,alloc_err_msg);
                    /* WARNING: Subroutine does not return */
  exit(0);
}



/* ===== UNIT END 0042acb0_FUN_0042acb0 ===== */
/* ===== UNIT BEGIN 0042aee0_FUN_0042aee0 BYTES=258 SHA256=99619626823b62a2d95c772eda31eebadab5edece0a10f274924aa3def064dc3 ===== */
/* 0042aee0 server_test_signal_exit_cb (was FUN_0042aee0) */
void server_test_signal_exit_cb(void) __asm__("FUN_0042aee0");
void server_test_signal_exit_cb(void)

{
  key_deinit();
                    /* WARNING: Subroutine does not return */
  exit(0);
}



/* ===== UNIT END 0042aee0_FUN_0042aee0 ===== */
/* ===== UNIT BEGIN 0042af94_FUN_0042af94 BYTES=863 SHA256=184cec2d1fb7d7eac0d1dc58754f7dc50c7f658c15f488c34f653e2a1f2332da ===== */
/* 0042af94 server_test_lost_range_add (was FUN_0042af94) */
void server_test_lost_range_add(int first_lost,int last_lost) __asm__("FUN_0042af94");
void server_test_lost_range_add(int first_lost,int last_lost)

{
  short seq_short;
  int i;
  int lost_span;
  uint lost_cnt;
  
  lost_span = (last_lost - first_lost) + -1;
  if (lost_span < 1) {
    if (lost_span < -1) {
      g_link_test_lost_cnt = g_link_test_lost_cnt - 1;
      return;
    }
  }
  else {
    i = 0;
    lost_cnt = (uint)g_link_test_lost_cnt;
    do {
      seq_short = (short)i;
      i = i + 1;
      *(short_u *)(&g_link_test_result_hdr + ((lost_cnt & 0xff) + 4) * 2) = seq_short + (short)first_lost + 1;
      lost_cnt = (uint)g_link_test_lost_cnt + i;
    } while (i < lost_span);
    g_link_test_lost_cnt = ((char)(last_lost - first_lost) + g_link_test_lost_cnt) - 1;
  }
  return;
}



/* ===== UNIT END 0042af94_FUN_0042af94 ===== */
/* ===== UNIT BEGIN 0042b018_FUN_0042b018 BYTES=1214 SHA256=01022e82674da832cd55612e1bce07dad5de4ee00ad7fa69343802ee3d28dd0f ===== */
/* 0042b018 server_test_lost_report_cb (was FUN_0042b018) */
void server_test_lost_report_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b018");
void server_test_lost_report_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: seq_raw is the report sequence; p_seq_word scans the lost-sequence table. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint seq_raw;
  ushort *p_seq_word;
  ushort *p_next_seq_word;
  undefined1 sendcfg_ctx [28];
  
  seq_raw = *(uint *)(event_msg + 0xf);
  server_test_lost_range_add(g_link_test_last_seq,
               (seq_raw << 0x18 | seq_raw >> 0x18 | seq_raw >> 8 & 0xff00 | (seq_raw & 0xff00) << 8) - 1);
  g_link_test_last_seq = 0xffffffff;
  p_seq_word = &g_link_test_lost_seq_tab;
  do {
    p_next_seq_word = p_seq_word + 1;
    *p_seq_word = *p_seq_word >> 8 | *p_seq_word << 8;
    p_seq_word = p_next_seq_word;
  } while (p_next_seq_word != (ushort *)&g_link_test_thread);
  protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x94,&g_link_test_result_buf,0x1ef);
  memset(&g_link_test_result_buf,0,0x180);
  return;
}



/* ===== UNIT END 0042b018_FUN_0042b018 ===== */
/* ===== UNIT BEGIN 0042b114_FUN_0042b114 BYTES=1852 SHA256=d5f20ac8ba74dae45cd1d8a48b1a4aa100a25dab0ae91b4f8cfabb97899f91b3 ===== */
/* 0042b114 server_test_rx_stats_cb (was FUN_0042b114) */
void server_test_rx_stats_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b114");
void server_test_rx_stats_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: cmp_flag marks a backwards sequence; field_val holds payload words. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint cmp_flag;
  uint prev_seq;
  uint timestamp_be;
  uint field_val;
  undefined1 sendcfg_ctx [28];
  
  prev_seq = g_link_test_last_seq;
  cmp_flag = *(uint *)(event_msg + 0xf);
  field_val = cmp_flag << 0x18 | cmp_flag >> 0x18 | cmp_flag >> 8 & 0xff00 | (cmp_flag & 0xff00) << 8;
  server_test_lost_range_add(g_link_test_last_seq,field_val);
  cmp_flag = (uint)((int)field_val < (int)prev_seq);
  g_link_test_last_seq = field_val;
  if (cmp_flag != 0) {
    g_link_test_last_seq = prev_seq;
  }
  field_val = *(uint *)(event_msg + 0x13);
  prev_seq = event_msg + 0x17U & 3;
  timestamp_be = field_val << 0x18 | field_val >> 0x18 | (field_val & 0xff0000) >> 8 | (field_val & 0xff00) << 8;
  field_val = event_msg + 0x1aU & 3;
  prev_seq = (*(int_u *)((event_msg + 0x17U) - prev_seq) << prev_seq * 8 | cmp_flag & 0xffffffffU >> (4 - prev_seq) * 8
          ) & -1 << (field_val + 1) * 8 | *(uint *)((event_msg + 0x1aU) - field_val) >> (3 - field_val) * 8;
  g_link_test_last_delay = timestamp_be - g_link_test_last_timestamp;
  g_link_test_last_data = prev_seq << 0x18 | prev_seq >> 0x18 | (prev_seq & 0xff0000) >> 8 | (prev_seq & 0xff00) << 8;
  g_link_test_last_timestamp = timestamp_be;
  protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x93,event_msg + 0xf,
                (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  return;
}



/* ===== UNIT END 0042b114_FUN_0042b114 ===== */
/* ===== UNIT BEGIN 0042b874_thread_test_init BYTES=225 SHA256=659103265de19ed5c7109e3a0bacf6d4aaf4b42831fb75d5f207b24841595f51 ===== */
/* 0042b874 thread_test_init */

undefined4 thread_test_init(void)

{
  dbgv("pcreate",(unsigned)(test_thread)), pthread_create((pthread_t *)&g_link_test_thread,(pthread_attr_t *)0x0,test_thread,(void *)0x0);
  return 0;
}



/* ===== UNIT END 0042b874_thread_test_init ===== */
/* ===== UNIT BEGIN 0042c40c_thread_user_interface_init BYTES=258 SHA256=9952bfeb7f458ecd1127f814b0b745d718f76816fbf7e71ea26230108239162d ===== */
/* 0042c40c thread_user_interface_init */

undefined4 thread_user_interface_init(void)

{
  dbgv("pcreate",(unsigned)(user_interface_thread)), pthread_create((pthread_t *)&g_ui_thread,(pthread_attr_t *)0x0,user_interface_thread,(void *)0x0);
  return 0;
}



/* ===== UNIT END 0042c40c_thread_user_interface_init ===== */
/* ===== UNIT BEGIN 0042f8f0_mon_camera_country_handler BYTES=214 SHA256=7123da8bb2c349cef7bfed31f61727b64b6f704e9eb0213649c6774dc002ecd2 ===== */
/* 0042f8f0 mon_camera_country_handler */

void mon_camera_country_handler(undefined4 cmd_ctx,int req_payload)

{
  g_camera_country_code = (uint)*(byte *)(req_payload + 0xf);
  g_camera_version = 1;
  return;
}



/* ===== UNIT END 0042f8f0_mon_camera_country_handler ===== */
/* ===== UNIT BEGIN 0042f90c_mon_camera_get_channel_2019_handler BYTES=211 SHA256=5922182677f2de870f426145285b17a49d547b8b84e7144ad70c808218abaa9c ===== */
/* 0042f90c mon_camera_get_channel_2019_handler */

void mon_camera_get_channel_2019_handler(undefined4 cmd_ctx,int req_payload)

{
  camera_update_cur_channel(*(undefined1 *)(req_payload + 0xf));
  return;
}



/* ===== UNIT END 0042f90c_mon_camera_get_channel_2019_handler ===== */
/* ===== UNIT BEGIN 0042f918_mon_camera_get_channel_2018_handler BYTES=212 SHA256=9e278b6085a80b259314e2922c06efac3c1fc0491a954e3231ca716e56d0ab6f ===== */
/* 0042f918 mon_camera_get_channel_2018_handler */

void mon_camera_get_channel_2018_handler(undefined4 cmd_ctx,int req_payload)

{
  camera_update_cur_channel(*(undefined1 *)(req_payload + 0x10));
  return;
}



/* ===== UNIT END 0042f918_mon_camera_get_channel_2018_handler ===== */
/* ===== UNIT BEGIN 0042f924_mon_camera_force_set_channel BYTES=179 SHA256=b4019da5a8510b8bed0033143f824bbc1e451782f4ec7698e0705f3477e8da55 ===== */
/* 0042f924 mon_camera_force_set_channel */

void mon_camera_force_set_channel(undefined1 channel)

{
  g_camera_force_channel = channel;
  camera_update_channel();
  return;
}



/* ===== UNIT END 0042f924_mon_camera_force_set_channel ===== */
/* ===== UNIT BEGIN 004302cc_mon_power_mgr_switch_current_update BYTES=670 SHA256=626a5e1490d9d270bfff4bc2ca667325c4516200ae7fd1836d287393e28a91ab ===== */
/* 004302cc mon_power_mgr_switch_current_update */

void mon_power_mgr_switch_current_update(void)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[6162];
#define switch_current_ch0 (*( undefined1 * )( __frame + 0 ))
#define switch_current_ch1 (*( undefined1 * )( __frame + 1 ))
#define switch_current_ch2 (*( undefined1 * )( __frame + 2 ))

  switch_current_ch0 = 0;
  switch_current_ch1 = 0;
  switch_current_ch2 = 0;
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1802,&switch_current_ch0,3);
  return;
}



/* ===== UNIT END 004302cc_mon_power_mgr_switch_current_update ===== */
/* ===== UNIT BEGIN 0043033c_mon_power_mgr_switch_current_handler BYTES=363 SHA256=91cb907fc7bbcdf6788605bddc9b8e0a7e085bd7884b4c08cbdcfb0134163f4e ===== */
/* 0043033c mon_power_mgr_switch_current_handler */

void mon_power_mgr_switch_current_handler(undefined4 cmd_ctx,int req_payload)

{
  g_power_mgr_switch_current_ch0 = *(undefined1 *)(req_payload + 0xf);
  g_power_mgr_switch_current_ch1 = *(undefined1 *)(req_payload + 0x10);
  g_power_mgr_switch_current_ch2 = *(undefined1 *)(req_payload + 0x11);
  return;
}



/* ===== UNIT END 0043033c_mon_power_mgr_switch_current_handler ===== */
/* ===== UNIT BEGIN 004428a0_module_state_errno_init BYTES=2366 SHA256=5b246e17461eb7bcbe4cc16b645b3aea9b51814bc2a654457794a4d022cbfe58 ===== */
/* 004428a0 module_state_errno_init */

#define k_mse_entry_count 0x21 /* number of errno table entries */
#define k_mse_tab_size 0x4100 /* serialized errno string table size */
#define k_mse_line_size 0x80 /* fgets line buffer bound */
#define k_mse_name_max 0x40 /* max error-name length stored per entry */
#define k_mse_entry_stride 0x41 /* code byte + 64-byte name per entry */
#define k_mse_str_tab_end 0x1897861 /* end address of the errno string table */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void module_state_errno_init(void)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  FILE *fp;
  char *p_token;
  int errno_code;
  size_t name_len;
  size_t copy_len;
  undefined *p_entry;
  undefined *p_next_entry;
  char line_buf [132];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  /* Load the module-state errno CSV: one byte code plus up to 64 chars of text per entry. */
  memset(&g_module_state_errno_code_tab,0xff,k_mse_entry_count);
  _module_state_errno_fault = 0;
  g_module_state_errno_fault_flags = 0;
  g_module_state_errno_fault_mask_hi = 0;
  g_module_state_errno_fault_mask_lo = 0;
  fp = fopen("/etc/robomaster/config/module_state_errno.csv","r");
  if (fp == (FILE *)0x0) {
    fputs("failed to open file for reading\n",stderr);
    g_module_state_errno_loaded = 0xffffffff;
    { unsigned r; __asm__ volatile("lw %0,204($30)":"=r"(r)); if(r!=exp_ra) dbgv("mse_mid",r); }
  }
  else {
    memset(&g_module_state_errno_tab,0,k_mse_tab_size);
    p_entry = &g_module_state_errno_str_tab;
    do {
      p_token = fgets(line_buf,k_mse_line_size,fp);
      if (p_token == (char *)0x0) break;
      p_token = strtok(line_buf,",");
      errno_code = atoi(p_token);
      p_token = strtok((char *)0x0,",");
      p_entry[-1] = (char)errno_code;
      name_len = strlen(p_token);
      copy_len = k_mse_name_max;
      if ((name_len & 0xff) < k_mse_name_max) {
        copy_len = name_len & 0xff;
      }
      p_next_entry = p_entry + k_mse_entry_stride;
      memcpy(p_entry,p_token,copy_len);
      p_entry = p_next_entry;
    } while (p_next_entry != (undefined *)k_mse_str_tab_end);
    fclose(fp);
    g_module_state_errno_loaded = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,204($30)":"=r"(r)); if(r!=exp_ra){ dbgv("mse_chg",r); dbgv("mse_exp",exp_ra);} }
  return;
}



/* ===== UNIT END 004428a0_module_state_errno_init ===== */
/* ===== UNIT BEGIN 004429fc_module_state_errno_get_str BYTES=524 SHA256=ebc038349c8cac7ecbd342e927b3f5a3a7a45416201a41b5b08c3f0655024ce6 ===== */
/* 004429fc module_state_errno_get_str */

#define k_mse_code_mask 0xff /* errno code is a single byte */
#define k_mse_entry_stride 0x41 /* code byte + 64-byte name per entry */

undefined * module_state_errno_get_str(uint errno_code)

{
  /* Lazily load the errno table; return the 65-byte name record for a code. */
  if (g_module_state_errno_loaded == -1) {
    module_state_errno_init();
    return (undefined *)0x0;
  }
  return &g_module_state_errno_str_tab + (errno_code & k_mse_code_mask) * k_mse_entry_stride;
}



/* ===== UNIT END 004429fc_module_state_errno_get_str ===== */
/* ===== UNIT BEGIN 00442a4c_module_state_errno_set BYTES=266 SHA256=1ee42e900feb7b6e67a52ca61bd7e5b7ea6bb7af9673746b8d9c98e783c28270 ===== */
/* 00442a4c module_state_errno_set */

#define k_mse_code_mask 0xff /* errno code is a single byte */

void module_state_errno_set(uint errno_code,undefined1 code_value)

{
  (&g_module_state_errno_code_tab)[errno_code & k_mse_code_mask] = code_value;
  return;
}



/* ===== UNIT END 00442a4c_module_state_errno_set ===== */
/* ===== UNIT BEGIN 00442a64_module_state_errno_get BYTES=234 SHA256=e89f99b09ca550841cebdbc95fbe35ed54b64438e8e292943897ecb69f9fd4b2 ===== */
/* 00442a64 module_state_errno_get */

#define k_mse_code_mask 0xff /* errno code is a single byte */

undefined1 module_state_errno_get(uint errno_code)

{
  return (&g_module_state_errno_code_tab)[errno_code & k_mse_code_mask];
}



/* ===== UNIT END 00442a64_module_state_errno_get ===== */
/* ===== UNIT BEGIN 00442a80_module_state_errno_fault_add BYTES=791 SHA256=2d6a47fc7bbc44354d51b0793b6f07f49c72f246f520b355f524038ab33002c7 ===== */
/* 00442a80 module_state_errno_fault_add */

void module_state_errno_fault_add(undefined1 fault_bit)

{
  uint old_mask_hi;
  uint old_mask_lo;
  uint shift_out;
  undefined8 bit_value;
  
  /* Set the fault bit in the 64-bit mask and bump the fault counter if it was clear. */
  old_mask_lo = g_module_state_errno_fault_mask_lo;
  old_mask_hi = g_module_state_errno_fault_mask_hi;
  __lshrdi3(g_module_state_errno_fault_mask_hi,g_module_state_errno_fault_mask_lo,fault_bit);
  if ((shift_out & 1) == 0) {
    module_state_errno_fault = module_state_errno_fault + '\x01';
  }
  bit_value = __ashldi3(0,1,fault_bit);
  g_module_state_errno_fault_mask_lo = (uint)bit_value | old_mask_lo;
  g_module_state_errno_fault_mask_hi = (uint)((ulonglong)bit_value >> 0x20) | old_mask_hi;
  return;
}



/* ===== UNIT END 00442a80_module_state_errno_fault_add ===== */
/* ===== UNIT BEGIN 00442b18_module_state_errno_fault_del BYTES=789 SHA256=d13c6d978a50ee2e38949de206e1dcbdd989b77aa6753ab79e51080d4719033f ===== */
/* 00442b18 module_state_errno_fault_del */

void module_state_errno_fault_del(undefined1 fault_bit)

{
  uint old_mask_hi;
  uint old_mask_lo;
  uint shift_out;
  undefined8 bit_value;
  
  /* Clear the fault bit in the 64-bit mask and drop the fault counter if it was set. */
  old_mask_lo = g_module_state_errno_fault_mask_lo;
  old_mask_hi = g_module_state_errno_fault_mask_hi;
  __lshrdi3(g_module_state_errno_fault_mask_hi,g_module_state_errno_fault_mask_lo,fault_bit);
  if ((shift_out & 1) != 0) {
    module_state_errno_fault = module_state_errno_fault + -1;
  }
  bit_value = __ashldi3(0,1,fault_bit);
  g_module_state_errno_fault_mask_hi = ~(uint)((ulonglong)bit_value >> 0x20) & old_mask_hi;
  g_module_state_errno_fault_mask_lo = ~(uint)bit_value & old_mask_lo;
  return;
}



/* ===== UNIT END 00442b18_module_state_errno_fault_del ===== */
/* ===== UNIT BEGIN 00442bb8_module_state_errno_fault_get BYTES=319 SHA256=c084e5f1ba28ad75c87c94756c0479810adde0cab24604f20b776106d8771945 ===== */
/* 00442bb8 module_state_errno_fault_get */

#define k_mse_fault_state_size 0x10 /* fault counter + hi/lo masks */

void module_state_errno_fault_get(void *out_state)

{
  /* Copy the fault counter and both mask words to out_state. */
  memcpy(out_state,&module_state_errno_fault,k_mse_fault_state_size);
  return;
}



/* ===== UNIT END 00442bb8_module_state_errno_fault_get ===== */
/* ===== UNIT BEGIN 00442be0_module_state_errno_fault_inuse_get BYTES=993 SHA256=42336a2c7f0985c397ce5d243e8e597fe1c66feddda4a6442f99e044f0191bb2 ===== */
/* 00442be0 module_state_errno_fault_inuse_get */

#define k_mse_fault_bits 0x40 /* 64 fault bits in the mask */

char * module_state_errno_fault_inuse_get(char *out_info)

{
  uint shift_out;
  int bit_idx;
  char inuse_count;
  undefined1 module_inuse [8];
  unsigned char __pad16[16]; unsigned char __frame[32];
#define mask_hi (*( uint * )( __frame + 0 ))
#define mask_lo (*( uint * )( __frame + 4 ))

  /* Count fault bits that correspond to modules currently in use. */
  RobotState_ModuleGetInUse(module_inuse);
  mask_hi = mask_hi & g_module_state_errno_fault_mask_hi;
  mask_lo = mask_lo & g_module_state_errno_fault_mask_lo;
  bit_idx = 0;
  inuse_count = '\0';
  do {
    __lshrdi3(mask_hi,mask_lo,bit_idx);
    if ((shift_out & 1) != 0) {
      inuse_count = inuse_count + '\x01';
    }
    bit_idx = bit_idx + 1;
  } while (bit_idx != k_mse_fault_bits);
  *out_info = inuse_count;
  *(uint *)(out_info + 8) = mask_hi;
  *(uint *)(out_info + 0xc) = mask_lo;
  return out_info;
}



/* ===== UNIT END 00442be0_module_state_errno_fault_inuse_get ===== */
/* ===== UNIT BEGIN 00442c9c_module_state_errno_self_set BYTES=164 SHA256=fe07785d96d51f8dd2181bb22a80ceb1c50fd44903fbcb7df010a41126278891 ===== */
/* 00442c9c module_state_errno_self_set */

void module_state_errno_self_set(undefined1 code_value)

{
  g_module_state_errno_self_code = code_value;
  return;
}



/* ===== UNIT END 00442c9c_module_state_errno_self_set ===== */
/* ===== UNIT BEGIN 00442ca8_module_state_errno_self_get BYTES=137 SHA256=44a10b83aba6b822eee9fa12fecfb8a3aed9327f216dc626dd9df833f303febe ===== */
/* 00442ca8 module_state_errno_self_get */

undefined1 module_state_errno_self_get(void)

{
  return g_module_state_errno_self_code;
}



/* ===== UNIT END 00442ca8_module_state_errno_self_get ===== */
/* ===== UNIT BEGIN 00442cb8_module_state_errno_self_loop BYTES=102 SHA256=efb62f0902bda8ca3cd1e45d6f6d2f02bc12ce19ca09336644334e1b327cbc93 ===== */
/* 00442cb8 module_state_errno_self_loop */

void module_state_errno_self_loop(void)

{
  return;
}



/* ===== UNIT END 00442cb8_module_state_errno_self_loop ===== */
/* ===== UNIT BEGIN 00442cc0_FUN_00442cc0 BYTES=1561 SHA256=0969ee81c186c73288c1e55892f7689f1db333bf274d7eed62cc128d16658e0a ===== */
/* 00442cc0 param_repair_index (was FUN_00442cc0) */

#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_rec_size 0xc /* 12-byte on-disk param record */
#define k_param_repair_err 0xffffffff /* -1: seek/read failure */
undefined4 param_repair_index(undefined *param_handle) __asm__("FUN_00442cc0");
undefined4 param_repair_index(undefined *param_handle)

{
  __off_t seek_pos;
  ssize_t nread;
  unsigned char __pad16[16]; unsigned char __frame[80];
#define rec_offset (*( __off_t * )( __frame + 0 ))
#define rec_delta (*( int_u * )( __frame + 4 ))
#define rec_field8 (*( undefined4 * )( __frame + 8 ))

  /* Re-number 12-byte param records so each record offset matches its file position. */
  rec_offset = 0;
  rec_delta = 0;
  rec_field8 = 0;
  if (param_handle == (undefined *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (-1 < *(int_u *)(param_handle + k_param_fd_off)) {
    while (seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0), -1 < seek_pos) {
      nread = read(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
      if (nread < 1) {
        return 0;
      }
      if (rec_offset != seek_pos + rec_delta) {
        rec_offset = seek_pos + rec_delta;
        seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),seek_pos,0);
        if (seek_pos < 0) {
          return k_param_repair_err;
        }
        write(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
      }
    }
  }
  return k_param_repair_err;
}



/* ===== UNIT END 00442cc0_FUN_00442cc0 ===== */
/* ===== UNIT BEGIN 00442d84_FUN_00442d84 BYTES=1093 SHA256=de3296dbc06a844d548e5eeda90bef6bae13284e00c772c72ce47f5aab227c2f ===== */
/* 00442d84 param_fd_copy (was FUN_00442d84) */

#define k_param_copy_buf 0x40 /* copy chunk buffer size */
#define k_param_copy_chunk_max 0x41 /* full-buffer threshold */
#define k_param_copy_err 0xffffffff /* -1: read/write failure */
undefined4 param_fd_copy(int out_fd,int in_fd,size_t count) __asm__("FUN_00442d84");
undefined4 param_fd_copy(int out_fd,int in_fd,size_t count)

{
  size_t chunk_len;
  ssize_t written;
  undefined1 copy_buf [64];
  
  /* Copy count bytes from in_fd to out_fd through a fixed chunk buffer. */
  if ((-1 < out_fd) && (-1 < in_fd)) {
    do {
      if (count == 0) {
        return 0;
      }
      chunk_len = k_param_copy_buf;
      if (((int)count < k_param_copy_chunk_max) && (-1 < (int)count)) {
        chunk_len = count;
      }
      chunk_len = read(in_fd,copy_buf,chunk_len);
      if (chunk_len == 0) {
        return 0;
      }
      if ((int)chunk_len < 0) {
        return k_param_copy_err;
      }
      written = write(out_fd,copy_buf,chunk_len);
      count = count - written;
    } while (-1 < written);
  }
  return k_param_copy_err;
}



/* ===== UNIT END 00442d84_FUN_00442d84 ===== */
/* ===== UNIT BEGIN 00442e2c_param_init BYTES=2922 SHA256=eeec2011fddc10610becd406cc7100908d308621edab9400e59cb5166b68bac6 ===== */
/* 00442e2c param_init */

#define k_param_path_size 0x40 /* path buffer size; fd lives at this handle offset */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_open_read_write_create 0x102 /* O_RDWR|O_CREAT */
#define k_param_file_mode 0x1a4 /* 0644 permissions for param.dat */
#define k_param_path_last 0x3f /* last index of the path buffer */
#define k_param_err (-1) /* -1: generic param failure */

int param_init(char *param_handle,void *path,size_t path_len)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int fd;
  int rc;
  char backup_path [72];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  /* Param handle layout: path buffer, then fd, then mutex; open or create the backing file. */
  if (param_handle == (char *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (path == (void *)0x0) {
    strncpy(param_handle,"/etc/robomaster/config/param.dat",k_param_path_size);
  }
  else if ((int)path_len < k_param_path_size) {
    memcpy(param_handle,path,path_len);
    *(undefined1 *)((int)path + path_len) = 0;
  }
  else {
    memcpy(param_handle,path,k_param_path_size);
    *(undefined1 *)((int)path + k_param_path_last) = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_pre",r); }
  fd = open(param_handle,k_open_read_write_create,k_param_file_mode);
  *(int_u *)(param_handle + k_param_path_size) = fd;
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_open",r); }
  rc = k_param_err;
  if (fd < 0) {
    strcpy(backup_path,param_handle);
    strcat(backup_path,"~");
    rc = rename(backup_path,param_handle);
    if (rc == 0) {
      { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_pre",r); }
  fd = open(param_handle,k_open_read_write_create,k_param_file_mode);
      *(int_u *)(param_handle + k_param_path_size) = fd;
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_open",r); }
      if (fd == k_param_err) {
        return k_param_err;
      }
    }
  }
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_mid",r); }
  param_repair_index(param_handle);
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_fun",r); }
  fd = pthread_mutex_init((pthread_mutex_t *)(param_handle + k_param_mutex_off),(pthread_mutexattr_t *)0x0);
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_mtx",r); }
  if (fd != 0) {
    rc = k_param_err;
  }
  { unsigned r,sa,sb; __asm__ volatile("lw %0,156($30)":"=r"(r)); __asm__ volatile("move %0,$29":"=r"(sa)); __asm__ volatile("move %0,$30":"=r"(sb));
    if(r!=exp_ra) dbgv("pi_chg_ret",r); if(sa!=sb){ dbgv("pi_sp",sa); dbgv("pi_fp",sb); __asm__ volatile("lw %0,148($29)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_sp",r); }
  }
  return rc;
}



/* ===== UNIT END 00442e2c_param_init ===== */
/* ===== UNIT BEGIN 00442f50_param_write BYTES=3667 SHA256=505292a7a2e9a0c3249f0ab90fb04a6be6635010618f63d1e5691c29ecdac2e2 ===== */
/* 00442f50 param_write */

#define k_param_rec_size 0xc /* 12-byte param record */
#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_open_write_create_trunc 0x301 /* O_WRONLY|O_CREAT|O_TRUNC */
#define k_param_file_mode 0x1a4 /* 0644 permissions for param.dat */
#define k_open_read_write 2 /* O_RDWR */
#define k_param_copy_all 0xffffffff /* copy the rest of the file (size -1) */

int param_write(char *param_handle,int param_id,void *data,size_t data_len)

{
  __off_t seek_pos;
  ssize_t nread;
  int cmp_rc;
  __off_t file_start;
  int fd;
  pthread_mutex_t *p_mutex;
  char scratch_buf [68];
  unsigned char __pad16[16]; unsigned char __frame[80];
#define rec_offset (*( __off_t * )( __frame + 0 ))
#define rec_size (*( int_u * )( __frame + 4 ))
#define rec_id (*( undefined4 * )( __frame + 8 ))

  /* Update or append a param record; rewrite the file through a temporary when the size changes. */
  rec_offset = 0;
  rec_size = 0;
  rec_id = 0;
  if (param_id == 0) {
    return -1;
  }
  if (param_handle == (char *)0x0) {
    param_handle = &g_param_default_handle;
  }
  p_mutex = (pthread_mutex_t *)(param_handle + k_param_mutex_off);
  if (*(int_u *)(param_handle + k_param_fd_off) < 0) {
    return -1;
  }
  pthread_mutex_lock(p_mutex);
  do {
    seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0);
    if (seek_pos < 0) goto LAB_00443138;
    rec_size = 0;
    nread = read(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
    if (nread == 0) {
      fd = 0;
      if (data_len == 0) goto LAB_004431b0;
      rec_size = data_len + k_param_rec_size;
      rec_offset = seek_pos + rec_size;
      rec_id = param_id;
      write(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size);
      goto LAB_00443074;
    }
  } while (rec_id != param_id);
  if (rec_size - 0xcU == data_len) {
    cmp_rc = memcmp(scratch_buf + 0x50,data,data_len);
    fd = 0;
    if (cmp_rc == 0) goto LAB_004431b0;
    seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),seek_pos + k_param_rec_size,0);
    if (-1 < seek_pos) {
LAB_00443074:
      fd = 0;
      write(*(int_u *)(param_handle + k_param_fd_off),data,data_len);
      goto LAB_004431b0;
    }
    goto LAB_00443138;
  }
  strcpy(scratch_buf,param_handle);
  strcat(scratch_buf,"~");
  fd = open(scratch_buf,k_open_write_create_trunc,k_param_file_mode);
  if (fd == -1) {
LAB_004430c4:
    fd = -1;
LAB_004431b0:
    pthread_mutex_unlock(p_mutex);
    return fd >> 0x1f;
  }
  file_start = lseek(*(int_u *)(param_handle + k_param_fd_off),0,0);
  if (-1 < file_start) {
    param_fd_copy(fd,*(undefined4 *)(param_handle + k_param_fd_off),seek_pos);
    if (data_len != 0) {
      rec_size = data_len + k_param_rec_size;
      write(fd,&rec_offset,k_param_rec_size);
      write(fd,data,data_len);
    }
    seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0);
    if (-1 < seek_pos) {
      param_fd_copy(fd,*(undefined4 *)(param_handle + k_param_fd_off),k_param_copy_all);
      close(fd);
      close(*(int_u *)(param_handle + k_param_fd_off));
      fd = unlink(param_handle);
      if ((fd != 0) || (fd = rename(scratch_buf,param_handle), fd != 0)) goto LAB_004431b0;
      cmp_rc = open(param_handle,k_open_read_write,k_param_file_mode);
      *(int_u *)(param_handle + k_param_fd_off) = cmp_rc;
      if (cmp_rc != -1) {
        param_repair_index(param_handle);
        goto LAB_004431b0;
      }
      goto LAB_004430c4;
    }
  }
  close(fd);
LAB_00443138:
  pthread_mutex_unlock(p_mutex);
  return -1;
}



/* ===== UNIT END 00442f50_param_write ===== */
/* ===== UNIT BEGIN 004431ec_param_delete BYTES=207 SHA256=a79699d2bf01679fdec088c600611da4780533b516cb42a5cae0291d752e8e66 ===== */
/* 004431ec param_delete */

void param_delete(undefined4 param_handle,undefined4 param_id)

{
  /* Delete a param by writing a zero-length record. */
  param_write(param_handle,param_id,0,0);
  return;
}



/* ===== UNIT END 004431ec_param_delete ===== */
/* ===== UNIT BEGIN 004431f8_param_read BYTES=2734 SHA256=307b19dc3f33082ff8b11c95521e61dfa6900f8465b5114118c243fe292d71ae ===== */
/* 004431f8 param_read */

#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_rec_size 0xc /* 12-byte param record */
#define k_param_err (-1) /* -1: generic param failure */

int param_read(undefined *param_handle,int param_id,void *out_buf)

{
  __off_t seek_pos;
  ssize_t nread;
  size_t chunk;
  size_t copy_len;
  int rc;
  size_t remaining;
  pthread_mutex_t *p_mutex;
  undefined1 data_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[732];
extern void dbgv(const char*,unsigned);
#define rec_offset (*( __off_t * )( __frame + 0 ))
#define rec_size (*( int_u * )( __frame + 4 ))
#define rec_id (*( int_u * )( __frame + 8 ))

  { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_ent",r); }
  /* Scan the record table for param_id and copy its payload into out_buf. */
  rec_offset = 0;
  rec_size = 0;
  rec_id = 0;
  if (param_handle == (undefined *)0x0) {
    param_handle = &g_param_default_handle;
  }
  p_mutex = (pthread_mutex_t *)(param_handle + k_param_mutex_off);
  if (*(int_u *)(param_handle + k_param_fd_off) < 0) {
    rc = k_param_err;
  }
  else {
    pthread_mutex_lock(p_mutex); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_lock",r); }
    do {
      seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_offset,0); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_lseek",r); }
      if (seek_pos < 0) {
        pthread_mutex_unlock(p_mutex); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_unl1",r); }
        return k_param_err;
      }
      nread = read(*(int_u *)(param_handle + k_param_fd_off),&rec_offset,k_param_rec_size); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_read1",r); }
      if (nread < 1) {
        rc = k_param_err;
        goto LAB_00443308;
      }
    } while (rec_id != param_id);
    if (out_buf != (void *)0x0) {
      remaining = rec_size - k_param_rec_size;
      do {
        chunk = read(*(int_u *)(param_handle + k_param_fd_off),data_buf,remaining); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_read2",r); }
        if ((int)chunk < 1) break;
        copy_len = chunk;
        if ((int)remaining < (int)chunk) {
          copy_len = remaining;
        }
        remaining = remaining - chunk;
        memcpy(out_buf,data_buf,copy_len); { unsigned r; __asm__ volatile("lw %0,1492($30)":"=r"(r)); dbgv("pr_mcopy",r); }
        out_buf = (void *)((int)out_buf + chunk);
      } while (0 < (int)remaining);
    }
    rc = rec_size + -k_param_rec_size;
LAB_00443308:
    pthread_mutex_unlock(p_mutex);
  }
  return rc;
}



/* ===== UNIT END 004431f8_param_read ===== */
/* ===== UNIT BEGIN 0044333c_param_dalete_all BYTES=1314 SHA256=3dec5f2211599514a75c735ce877db8578677d3ad7ebbf81c37809a9fb6b8b89 ===== */
/* 0044333c param_dalete_all */

#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_open_read_write_create 0x102 /* O_RDWR|O_CREAT */
#define k_param_file_mode 0x1a4 /* 0644 permissions for param.dat */
#define k_param_err 0xffffffff /* -1: generic param failure */

undefined4 param_dalete_all(char *param_handle)

{
  int fd;
  undefined4 rc;
  char backup_path [72];
  
  /* Truncate param.dat and its backup file, serialized by the handle mutex. */
  if (param_handle == (char *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (*(int_u *)(param_handle + k_param_fd_off) < 0) {
    rc = k_param_err;
  }
  else {
    strcpy(backup_path,param_handle);
    strcat(backup_path,"~");
    pthread_mutex_lock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
    ftruncate(*(int_u *)(param_handle + k_param_fd_off),0);
    lseek(*(int_u *)(param_handle + k_param_fd_off),0,0);
    rc = *(undefined4 *)(param_handle + k_param_fd_off);
    fd = open(backup_path,k_open_read_write_create,k_param_file_mode);
    if (-1 < fd) {
      ftruncate(fd,0);
      lseek(fd,0,0);
      close(fd);
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
  }
  return rc;
}



/* ===== UNIT END 0044333c_param_dalete_all ===== */
/* ===== UNIT BEGIN 0044341c_param_preview_all BYTES=1408 SHA256=5d633d583055c036762f5e49d17ae59f8d77535b124d83074b53cdb9ee45366d ===== */
/* 0044341c param_preview_all */

#define k_param_fd_off 0x40 /* file descriptor offset in the param handle */
#define k_param_mutex_off 0x44 /* mutex offset in the param handle */
#define k_param_rec_size 0xc /* 12-byte param record */
#define k_param_preview_read_len 0x1ff /* payload read bound */

void param_preview_all(undefined *param_handle)

{
  __off_t seek_pos;
  ssize_t nread;
  undefined1 data_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[28];
#define rec_hdr (*( __off_t (*)[5] )( __frame + 0 ))
  /* Walk all param records: read each header and payload chunk. */
  rec_hdr[0] = 0;
  rec_hdr[1] = 0;
  rec_hdr[2] = 0;
  if (param_handle == (undefined *)0x0) {
    param_handle = &g_param_default_handle;
  }
  if (-1 < *(int_u *)(param_handle + k_param_fd_off)) {
    pthread_mutex_lock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
    while( true ) {
      seek_pos = lseek(*(int_u *)(param_handle + k_param_fd_off),rec_hdr[0],0);
      if (seek_pos < 0) break;
      nread = read(*(int_u *)(param_handle + k_param_fd_off),rec_hdr,k_param_rec_size);
      if (nread == 0) {
        pthread_mutex_unlock((pthread_mutex_t *)(param_handle + k_param_mutex_off));
        return;
      }
      nread = read(*(int_u *)(param_handle + k_param_fd_off),data_buf,k_param_preview_read_len);
      if (0 < nread) {
        data_buf[nread] = 0;
      }
    }
  }
  return;
}



/* ===== UNIT END 0044341c_param_preview_all ===== */
