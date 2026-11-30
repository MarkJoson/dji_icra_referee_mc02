/* 0043a9c4 append_crc16 */

void append_crc16(int param_1,uint param_2)

{
  undefined2 uVar1;
  
  if ((param_1 != 0) && (2 < param_2)) {
    uVar1 = get_crc16(param_1,param_2 - 2,0x1862);
    *(char *)(param_1 + (param_2 - 2)) = (char)uVar1;
    *(char *)(param_1 + param_2 + -1) = (char)((ushort)uVar1 >> 8);
  }
  return;
}


