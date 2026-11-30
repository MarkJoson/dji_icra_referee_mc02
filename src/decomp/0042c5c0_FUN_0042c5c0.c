/* 0042c5c0 robot_cfg_load_default (was FUN_0042c5c0) */
#define k_work_cfg_len 0x145
void robot_cfg_load_default(uint robot_type) __asm__("FUN_0042c5c0");
void robot_cfg_load_default(uint robot_type)

{
  /* wave 2: robot_type selects the default template copied by cfg_dst; entry_idx walks shooter entries. */
  void *cfg_dst;
  undefined4 endian_tmp;
  undefined *__src;
  int entry_idx;
  int next_idx;
  
  if (robot_type == 5) {
    __src = &k_workcfg_default_type_5;
  }
  else if (robot_type < 6) {
    if (robot_type == 2) {
      __src = &k_workcfg_default_type_2;
    }
    else if (robot_type < 3) {
      if (robot_type != 1) {
        return;
      }
      __src = &k_workcfg_default_type_1;
    }
    else if (robot_type == 3) {
      __src = &k_workcfg_default_type_3;
    }
    else {
      if (robot_type != 4) {
        return;
      }
      __src = &k_workcfg_default_type_4;
    }
  }
  else if (robot_type == 0x42) {
    __src = &k_workcfg_default_type_0x42;
  }
  else if (robot_type < 0x43) {
    if (robot_type != 0x41) {
      return;
    }
    __src = &k_workcfg_default_type_0x41;
  }
  else if (robot_type == 0x43) {
    __src = &k_workcfg_default_type_0x43;
  }
  else {
    if (robot_type != 0x80) {
      return;
    }
    __src = &k_workcfg_default_type_0x80;
  }
  cfg_dst = memcpy(workCfgTab,__src,k_work_cfg_len);
  entry_idx = 0;
  do {
    next_idx = entry_idx + 1;
    endian_tmp = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcb));
    *(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcb) = endian_tmp;
    endian_tmp = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcf));
    *(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xcf) = endian_tmp;
    endian_tmp = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xd3));
    *(undefined4 *)((int)cfg_dst + entry_idx * 0xc + 0xd3) = endian_tmp;
    entry_idx = next_idx;
  } while (next_idx != 10);
  return;
}


