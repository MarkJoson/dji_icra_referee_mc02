/* 0042c7b8 RobotCfgTab_Save */
#define k_work_cfg_len 0x145

int RobotCfgTab_Save(undefined1 robot_type,void *cfg_data)

{
  /* wave 2: cfg_data is saved under param_id; save_ret is returned to the caller. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined4 param_id;
  int cmp_ret;
  int save_ret;
  char *__s;
  undefined1 readback_buf [332];
  
  if (cfg_data == (void *)0x0) {
    save_ret = -1;
  }
  else {
    memset(readback_buf,0,k_work_cfg_len);
    append_crc16(cfg_data,k_work_cfg_len);
    param_id = robot_cfg_type_to_param_id(robot_type);
    param_read(0,param_id,readback_buf);
    cmp_ret = memcmp(readback_buf,cfg_data,k_work_cfg_len);
    save_ret = 0;
    if (cmp_ret != 0) {
      save_ret = param_write(0,param_id,cfg_data,k_work_cfg_len);
      if (save_ret < 0) {
        __s = "@@ kamin RobotCfgTab_Save fail.\r";
      }
      else {
        __s = "@@ kamin RobotCfgTab_Save success.\r";
      }
      puts(__s);
    }
  }
  return save_ret;
}


