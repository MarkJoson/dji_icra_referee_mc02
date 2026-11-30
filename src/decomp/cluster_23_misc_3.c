/* Cluster: misc_3
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0042d824_GetRobotTypeStr BYTES=1175 SHA256=5000b57d85c2f0fe8fdb507618e33cdf1df909cc7305f0433d39081dd09f2746 ===== */
/* 0042d824 GetRobotTypeStr */

undefined1 * GetRobotTypeStr(byte robot_type)

{
  if (robot_type == 6) {
    return COMM_ROBOT_TYPE_DARTLAUNCH;
  }
  if (robot_type < 7) {
    if (robot_type == 3) {
      return COMM_ROBOT_TYPE_ENGINEER;
    }
    if (robot_type < 4) {
      if (robot_type == 1) {
        return COMM_ROBOT_TYPE_STANDARD;
      }
      if (robot_type == 2) {
        return COMM_ROBOT_TYPE_HERO;
      }
    }
    else {
      if (robot_type == 4) {
        return COMM_ROBOT_TYPE_SENTRY;
      }
      if (robot_type == 5) {
        return COMM_ROBOT_TYPE_AERIAL;
      }
    }
  }
  else {
    if (robot_type == 0x41) {
      return COMM_ROBOT_TYPE_EQUIPMENT_X;
    }
    if (robot_type < 0x42) {
      if (robot_type == 7) {
        return COMM_ROBOT_TYPE_RADAR;
      }
      if (robot_type == 8) {
        return COMM_ROBOT_TYPE_OUTPOST;
      }
    }
    else {
      if (robot_type == 0x43) {
        return COMM_ROBOT_TYPE_EQUIPMENT_Z;
      }
      if (robot_type < 0x43) {
        return COMM_ROBOT_TYPE_EQUIPMENT_Y;
      }
      if (robot_type == 0x80) {
        return COMM_ROBOT_TYPE_BASE;
      }
    }
  }
  return COMM_ROBOT_INVAILID;
}



/* ===== UNIT END 0042d824_GetRobotTypeStr ===== */
/* ===== UNIT BEGIN 0042d954_GetRobotNameStr BYTES=574 SHA256=787f16af53c35e68a4cbb7f3c9266af145791953f68a06cd70646e3dc51ea39c ===== */
/* 0042d954 GetRobotNameStr */

undefined * GetRobotNameStr(uint robot_id)

{
  undefined **p_name_table;
  
  robot_id = robot_id & 0xff;
  if (robot_id < 0xc9) {
    if (100 < robot_id) {
      robot_id = robot_id - 0x53 & 0xff;
    }
    if (0x22 < robot_id) {
      return COMM_ROBOT_INVAILID;
    }
    p_name_table = &p_comm_robot_id_red_name_table;
  }
  else {
    robot_id = robot_id + 0x38 & 0xff;
    if (10 < robot_id) {
      return COMM_ROBOT_INVAILID;
    }
    p_name_table = &p_comm_robot_id_neutral_name_table;
  }
  return p_name_table[robot_id - 1];
}



/* ===== UNIT END 0042d954_GetRobotNameStr ===== */
/* ===== UNIT BEGIN 0042d9cc_GetRobotNameStrDynamic BYTES=327 SHA256=01ecd37275955701135ad18585640a7f25889849739b57c843eb68cf36e0dfff ===== */
/* 0042d9cc GetRobotNameStrDynamic */

undefined * GetRobotNameStrDynamic(uint robot_id)

{
  char *fmt;
  
  robot_id = robot_id & 0xff;
  if (robot_id < 0x65) {
    fmt = "Red %d";
  }
  else {
    fmt = "Blue %d";
    robot_id = robot_id - 100;
  }
  sprintf(&g_robot_name_buf,fmt,robot_id);
  return &g_robot_name_buf;
}



/* ===== UNIT END 0042d9cc_GetRobotNameStrDynamic ===== */
/* ===== UNIT BEGIN 0042da20_GetModuleNameStr BYTES=218 SHA256=c68138e073e3cebf74b1c1abe166b4c0e559c82619417abf0cdf455dbcd4132a ===== */
/* 0042da20 GetModuleNameStr */

undefined * GetModuleNameStr(uint module_type)

{
  if ((module_type & 0xff) < 0x21) {
    return (&p_comm_module_name_table)[module_type & 0xff];
  }
  return COMM_ROBOT_INVAILID;
}



/* ===== UNIT END 0042da20_GetModuleNameStr ===== */
/* ===== UNIT BEGIN 0042da54_transform_idx_to_module_type BYTES=2041 SHA256=5b068447b3bbf89661513a2b639d8d45cb1e754b07aa554563c6af3c23596b13 ===== */
/* 0042da54 transform_idx_to_module_type */

char transform_idx_to_module_type(byte *module_info)

{
  byte module_type;
  char result;
  
  module_type = *module_info;
  if (module_type == 0xe) {
    result = -1;
    if ((module_info[1] & 0x1f) == 0) {
      return '\x10';
    }
  }
  else if (module_type < 0xf) {
    if (module_type == 4) {
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x0e';
      }
    }
    else if (module_type < 5) {
      if (module_type == 2) {
        result = -1;
        if ((module_info[1] & 0x1f) < 10) {
          return (module_info[1] & 0x1f) + 1;
        }
      }
      else {
        if (module_type != 3) {
          return -1;
        }
        result = -1;
        if ((module_info[1] & 0x1f) < 3) {
          return (module_info[1] & 0x1f) + 0xb;
        }
      }
    }
    else {
      if (module_type == 5) {
        return -((module_info[1] & 0x1f) != 0);
      }
      if (module_type != 6) {
        return -1;
      }
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x0f';
      }
    }
  }
  else if (module_type == 0x20) {
    result = -1;
    if ((module_info[1] & 0x1f) < 7) {
      return (module_info[1] & 0x1f) + 0x13;
    }
  }
  else if (module_type < 0x21) {
    if (module_type == 0xf) {
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x11';
      }
    }
    else {
      if (module_type != 0x10) {
        return -1;
      }
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x12';
      }
    }
  }
  else if (module_type == 0x22) {
    result = -1;
    if ((module_info[1] & 0x1f) < 3) {
      result = (module_info[1] & 0x1f) + 0x1d;
    }
  }
  else if (module_type < 0x22) {
    result = -1;
    if ((module_info[1] & 0x1f) < 3) {
      return (module_info[1] & 0x1f) + 0x1a;
    }
  }
  else {
    if (module_type != 0x80) {
      return -1;
    }
    result = -1;
    if ((module_info[1] & 0x1f) == 0) {
      return ' ';
    }
  }
  return result;
}



/* ===== UNIT END 0042da54_transform_idx_to_module_type ===== */
/* ===== UNIT BEGIN 0042e378_armon_mon_init BYTES=185 SHA256=e08ef0b04d7b79f676583ca83a232c7e7db8e07a2039b29fdbb19cc1d311f1ee ===== */
/* 0042e378 armon_mon_init */

void armon_mon_init(void)

{
  p_armor_mon_list = (undefined *)&p_armor_mon_list;
  p_armor_mon_list_tail = (undefined *)&p_armor_mon_list;
  return;
}



/* ===== UNIT END 0042e378_armon_mon_init ===== */
/* ===== UNIT BEGIN 0042e38c_armon_set_autoid_state BYTES=134 SHA256=ba4afe22d8a95ffc9acac70fa32158a3ca861bde5d31df9e083ef432178ca300 ===== */
/* 0042e38c armon_set_autoid_state */

void armon_set_autoid_state(undefined4 state)

{
  g_armor_autoid_state = state;
  return;
}



/* ===== UNIT END 0042e38c_armon_set_autoid_state ===== */
/* ===== UNIT BEGIN 0042f938_get_coredump_info BYTES=2004 SHA256=8b3b444385f809beec7cc5d138dcb3867505798d40f99c915ce703c52aedd090 ===== */
/* 0042f938 get_coredump_info */

void get_coredump_info(int_u *core_count,undefined4 *core_size_mb)

{
  undefined4 mib_scale_hi;
  undefined4 mib_scale_lo;
  int status;
  DIR *p_core_dir;
  dirent *p_dirent;
  char *p_core_name;
  undefined4 size_mb_f32;
  char *entry_name;
  undefined8 size_total_f64;
  undefined8 file_mib_f64;
  char core_path_buf [512];
  stat file_stat;
  stat dir_stat;
  
  *core_count = 0;
  *core_size_mb = 0;
  status = stat("/root/corefile",&dir_stat);
  if (status == 0) {
    if ((dir_stat.st_nlink & 0xf000) == 0x4000) {
      p_core_dir = opendir("/root/corefile");
      mib_scale_lo = k_coredump_mib_scale_lo;
      mib_scale_hi = k_coredump_mib_scale_hi;
      while( true ) {
        p_dirent = readdir(p_core_dir);
        entry_name = p_dirent->d_name;
        if (p_dirent == (dirent *)0x0) break;
        status = strcmp(entry_name,".");
        if (((status != 0) && (status = strcmp(entry_name,".."), status != 0)) &&
           (p_core_name = strstr(entry_name,"core"), p_core_name != (char *)0x0)) {
          snprintf(core_path_buf,0x200,"/root/corefile/%s",entry_name);
          stat(core_path_buf,&file_stat);
          *core_count = *core_count + 1;
          size_total_f64 = __extendsfdf2(*core_size_mb);
          file_mib_f64 = __floatsidf(file_stat.st_blocks);
          file_mib_f64 = __muldf3((int)((ulonglong)file_mib_f64 >> 0x20),(int)file_mib_f64,mib_scale_hi,mib_scale_lo);
          file_mib_f64 = __muldf3((int)((ulonglong)file_mib_f64 >> 0x20),(int)file_mib_f64,k_coredump_mib_scale_hi,k_coredump_mib_scale_lo);
          size_total_f64 = __adddf3((int)((ulonglong)size_total_f64 >> 0x20),(int)size_total_f64,
                           (int)((ulonglong)file_mib_f64 >> 0x20),(int)file_mib_f64);
          size_mb_f32 = __truncdfsf2((int)((ulonglong)size_total_f64 >> 0x20),(int)size_total_f64);
          *core_size_mb = size_mb_f32;
        }
      }
    }
    else {
      fix_system("rm -rf /root/corefile");
    }
  }
  return;
}



/* ===== UNIT END 0042f938_get_coredump_info ===== */
/* ===== UNIT BEGIN 0042faec_set_coredump_enable BYTES=1006 SHA256=9f199559a95187bf6357871997f6c22a0dc8e4e0e60af8aa75d2080cfa6b9f72 ===== */
/* 0042faec set_coredump_enable */

void set_coredump_enable(char enable,char persist)

{
  char *sysctl_cmd;
  char cmd_buf [256];
  undefined1 size_mb_buf [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define core_count (*( uint * )( __frame + 0 ))
  if (persist != '\0') {
    sysparam_set_coredump_enable(enable != '\0');
  }
  if (enable != '\0') {
    fix_system("mkdir /root/corefile");
    get_coredump_info(&core_count,size_mb_buf);
    if (core_count < 10) {
      fix_system("echo \"#!/bin/sh\" > /tmp/core_gz.sh");
      snprintf(cmd_buf,0x100,
               "echo \"exec /bin/gzip -f - >\\\"/root/corefile/core%d-\\$1-\\$2.gz\\\"\" >> /tmp/core_gz.sh"
               ,core_count);
      fix_system(cmd_buf);
      fix_system("chmod 755 /tmp/core_gz.sh");
      sysctl_cmd = "sysctl -w kernel.core_pattern=\"|/tmp/core_gz.sh %e %s\"";
      goto LAB_0042fb84;
    }
  }
  sysctl_cmd = "sysctl -w kernel.core_pattern=\" \"";
LAB_0042fb84:
  fix_system(sysctl_cmd);
  return;
}



/* ===== UNIT END 0042faec_set_coredump_enable ===== */
/* ===== UNIT BEGIN 0042fbc0_get_coredump_free_space BYTES=175 SHA256=be14a023969ce9fa7aa0fc0ee34133384f0319a56610c940319bf644be30e952 ===== */
/* 0042fbc0 get_coredump_free_space */

int get_coredump_free_space(void)

{
  statfs fs_stat;
  
  statfs("/root",&fs_stat);
  return fs_stat.f_bsize * fs_stat.f_bavail;
}



/* ===== UNIT END 0042fbc0_get_coredump_free_space ===== */
/* ===== UNIT BEGIN 0042fd3c_get_ir_code_verify BYTES=98 SHA256=e46b23f9dd2a134b744f6878ca06b905d156dfb5769d81cb930a88543317bc2c ===== */
/* 0042fd3c get_ir_code_verify */

undefined4 get_ir_code_verify(void)

{
  return g_ir_code;
}



/* ===== UNIT END 0042fd3c_get_ir_code_verify ===== */
/* ===== UNIT BEGIN 004312ac_update_random_ip_addr BYTES=934 SHA256=d2cb851e7b27d0903ce3e7ffbfe85b977811829cdab95ec7e63413e61396216b ===== */
/* 004312ac update_random_ip_addr */

/* WARNING: Removing unreachable block (ram,0x00431348) */

void update_random_ip_addr(int req_ptr)

{
  uint robot_id;
  int status;
  char ip_last_octet;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define rand_buf (*( byte (*)[12] )( __frame + 0 ))
  robot_id = sysparam_get_robotid();
  if ((robot_id - 1 & 0xff) < 200) {
    if (0xb < robot_id) {
      ip_last_octet = '\0';
      if (robot_id < 0x70) {
        ip_last_octet = ((char)robot_id + -100) * '\x05' + 'F';
      }
      goto LAB_00431318;
    }
    ip_last_octet = (char)(robot_id << 2);
  }
  else {
    robot_id = 1;
    ip_last_octet = '\x04';
  }
  ip_last_octet = (char)robot_id + ip_last_octet + '\x0f';
LAB_00431318:
  status = read_dev_urandom(rand_buf,1);
  if (status != 0) {
    status = rand();
    rand_buf[0] = (byte)status;
  }
  *(byte *)(req_ptr + 3) = ip_last_octet + rand_buf[0] % 5;
  return;
}



/* ===== UNIT END 004312ac_update_random_ip_addr ===== */
/* ===== UNIT BEGIN 004318f8_enter_game_area BYTES=668 SHA256=cf2dfacfea8ac00845137417feb6f43ecc694e7b604c0d980d73b779c6fddace ===== */
/* 004318f8 enter_game_area */

void enter_game_area(void)

{
  int status;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define watchdog_cfg (*( undefined4 (*)[2] )( __frame + 0 ))
  watchdog_cfg[0] = 0;
  status = get_dec_from_file("/etc/robomaster/config/country_code_watchdog",watchdog_cfg);
  if (status != 0) {
    set_dec_to_file("/etc/robomaster/config/country_code_watchdog",0);
    watchdog_cfg[0] = 0;
  }
  status = get_country_code();
  if (status != 0x184) {
    set_country_code(0x184,1);
    set_country_code(0x184,0);
    switch_to_country_code(0x184);
  }
  set_dec_to_file("/etc/robomaster/config/country_code_watchdog",4);
  return;
}



/* ===== UNIT END 004318f8_enter_game_area ===== */
/* ===== UNIT BEGIN 00431b08_enter_custom_area BYTES=614 SHA256=d260bb6f0b6e38280562886734de2f4eb15525d9ea8905e86b1baeda8ca6e276 ===== */
/* 00431b08 enter_custom_area */

void enter_custom_area(void)

{
  bool has_count;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define watchdog_cfg (*( int (*)[2] )( __frame + 0 ))
  watchdog_cfg[0] = 0;
  get_dec_from_file("/etc/robomaster/config/country_code_watchdog",watchdog_cfg);
  if (watchdog_cfg[0] == 1) {
    set_country_code(0x188,1);
    set_country_code(0x188,0);
    switch_to_country_code(0x188);
  }
  has_count = watchdog_cfg[0] != 0;
  watchdog_cfg[0] = watchdog_cfg[0] + -1;
  if (has_count) {
    set_dec_to_file("/etc/robomaster/config/country_code_watchdog");
  }
  return;
}



/* ===== UNIT END 00431b08_enter_custom_area ===== */
/* ===== UNIT BEGIN 00432b9c_show_text BYTES=970 SHA256=48bfa8da9398cde35c62c62d892dd99d8a8848938b7869eea76406515bde3c8f ===== */
/* 00432b9c show_text */

void show_text(uint max_chars,uint x_start,undefined1 page_y,undefined4 fmt_args)

{
  uint fmt_len;
  int char_idx;
  uint limit_len;
  undefined4 va_arg0;
  unsigned char __pad16[16]; unsigned char __frame[136];
#define text_buf (*( byte (*)[128] )( __frame + 0 ))
  undefined4 *p_args;
  
  va_arg0 = fmt_args;
  memset(text_buf,0,0x80);
  p_args = &va_arg0;
  fmt_len = vsnprintf((char *)text_buf,0x80,"%s",p_args);
  limit_len = fmt_len & 0xff;
  if ((max_chars & 0xff) < (fmt_len & 0xff)) {
    limit_len = max_chars & 0xff;
  }
  char_idx = 0;
  while (char_idx < (int)limit_len) {
    fmt_len = (uint)text_buf[char_idx];
    if (fmt_len - 0x20 < 0x5e) {
      oled_show_char(0,(x_start & 0xff) + char_idx * 6 & 0xff,page_y,fmt_len,0xc,0);
      char_idx = char_idx + 1;
    }
    else {
      buffer_ShowChinese1212(0,(x_start & 0xff) + char_idx * 6,page_y,0,text_buf + char_idx);
      char_idx = char_idx + 2;
    }
  }
  return;
}



/* ===== UNIT END 00432b9c_show_text ===== */
