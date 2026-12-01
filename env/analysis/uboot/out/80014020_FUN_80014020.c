/* 80014020 FUN_80014020 */

uint FUN_80014020(byte param_1)

{
  uint uVar1;
  
  uVar1 = (uint)(char)param_1;
  if ((param_1 & 0x60) == 0x40) {
    return uVar1 & 0xffffffbf;
  }
  if ((param_1 & 0x7f) == 0x3f) {
    uVar1 = uVar1 | 0x40;
  }
  return uVar1;
}


