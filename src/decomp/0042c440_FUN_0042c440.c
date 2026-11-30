/* 0042c440 robot_cfg_type_to_param_id (was FUN_0042c440) */
undefined4 robot_cfg_type_to_param_id(uint robot_type) __asm__("FUN_0042c440");
undefined4 robot_cfg_type_to_param_id(uint robot_type)

{
  /* wave 2: robot_type is mapped to type_id which yields the persisted param_id. */
  undefined4 param_id;
  uint type_id;
  
  param_id = 5;
  if (robot_type != 5) {
    if (robot_type < 6) {
      if (robot_type == 2) {
        return 3;
      }
      type_id = 1;
      if (robot_type < 3) {
        param_id = 2;
      }
      else {
        if (robot_type == 3) {
          return 4;
        }
        param_id = 6;
        type_id = 4;
      }
    }
    else {
      if (robot_type == 0x42) {
        return 9;
      }
      type_id = 0x41;
      if (robot_type < 0x43) {
        param_id = 8;
      }
      else {
        if (robot_type == 0x43) {
          return 10;
        }
        param_id = 7;
        type_id = 0x80;
      }
    }
    if (robot_type != type_id) {
      return 0;
    }
  }
  return param_id;
}


