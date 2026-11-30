/* 0043e378 pro_cmd_get_handler */
/* Renamed: param_1 -> cmd_id, iVar1 -> index, iVar2 -> byte_off */

undefined4 pro_cmd_get_handler(short cmd_id)

{
  int index;
  int byte_off;
  
  index = 0;
  byte_off = 0;
  while( true ) {
    if (*(short_u *)((int)&g_pro_cmd_cmd_tab + byte_off) == 0) {
      return 0;
    }
    index = index + 1;
    if (*(short_u *)((int)&g_pro_cmd_cmd_tab + byte_off) == cmd_id) break;
    byte_off = index * 8;
    if (index == 0x48) {
      return 0;
    }
  }
  return *(undefined4 *)((int)&g_pro_cmd_handler_tab + byte_off);
}


