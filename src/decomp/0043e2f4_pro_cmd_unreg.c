/* 0043e2f4 pro_cmd_unreg */
/* Renamed: param_1 -> cmd_id, iVar1 -> index, iVar3 -> byte_off, psVar2 -> slot */

undefined4 pro_cmd_unreg(short cmd_id)

{
  int index;
  short_u *slot;
  int byte_off;
  
  index = 0;
  byte_off = 0;
  do {
    index = index + 1;
    if (*(short_u *)((int)&g_pro_cmd_cmd_tab + byte_off) == cmd_id) {
      *(short_u *)((int)&g_pro_cmd_cmd_tab + byte_off) = 0;
      for (slot = &g_pro_cmd_cmd_tab + index * 4; slot != (short_u *)&malloc_faild_count;
          slot = slot + 4) {
        if (*slot != 0) {
          slot[-4] = *slot;
          *(undefined4 *)(slot + -2) = *(undefined4 *)(slot + 2);
        }
      }
      return 0;
    }
    byte_off = index * 8;
  } while (index != 0x48);
  return 0xffffffff;
}


