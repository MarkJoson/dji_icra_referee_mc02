/* 0043a810 append_crc8 */

void append_crc8(int param_1,uint param_2)

{
  undefined1 uVar1;
  
  if ((param_1 != 0) && (2 < param_2)) {
    uVar1 = get_crc8(param_1,param_2 - 1,0x77);
    *(undefined1 *)(param_1 + (param_2 - 1)) = uVar1;
  }
  return;
}


