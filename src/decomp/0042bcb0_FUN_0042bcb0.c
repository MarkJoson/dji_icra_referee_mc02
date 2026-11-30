/* 0042bcb0 FUN_0042bcb0 */

void FUN_0042bcb0(undefined4 param_1,int param_2)

{
  uint uVar1;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( byte (*)[12] )( __frame + 0 ))
  uVar1 = *(byte *)(param_2 + 0x17) & 3;
  if (uVar1 - 1 < 2) {
    local_10[0] = 0;
  }
  else {
    if (uVar1 != 3) {
      return;
    }
    local_10[0] = 0x50;
  }
  local_10[0] = local_10[0] | *(byte *)(param_2 + 9) & 0xf;
  FUN_0042bc2c(0x206,local_10,1);
  return;
}


