/* 0043e298 pro_cmd_reg */
/* Renamed: param_1 -> cmd_id, param_2 -> handler, iVar1 -> index, iVar2 -> byte_off */

undefined4 pro_cmd_reg(short cmd_id,undefined4 handler)

{
  int index;
  int byte_off;
  
  index = 0;
  byte_off = 0;
  while ((*(short_u *)((int)&g_pro_cmd_cmd_tab + byte_off) != cmd_id &&
         (*(short_u *)((int)&g_pro_cmd_cmd_tab + byte_off) != 0))) {
    index = index + 1;
    byte_off = index * 8;
    if (index == 0x48) {
      return 0xffffffff;
    }
  }
  *(short_u *)((int)&g_pro_cmd_cmd_tab + byte_off) = cmd_id;
  *(undefined4 *)((int)&g_pro_cmd_handler_tab + byte_off) = handler;
  return 0;
}


