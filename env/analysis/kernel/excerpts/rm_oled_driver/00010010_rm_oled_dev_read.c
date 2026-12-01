/* 00010010 rm_oled_dev_read */

uint rm_oled_dev_read(undefined4 param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint extraout_v1;
  uint uVar2;
  uint uVar3;
  int unaff_gp;
  
  memset(&DAT_000111f4,0,0x400);
  uVar2 = 0x400;
  if (param_3 < 0x401) {
    uVar2 = param_3;
  }
  uVar3 = uVar2;
  if (((uVar2 | param_2 | uVar2 + param_2) & *(uint *)(unaff_gp + 0x18)) == 0) {
    __copy_user(param_2,&DAT_000111f4);
    uVar2 = extraout_v1;
  }
  uVar1 = 0xffffffff;
  if (uVar3 == 0) {
    uVar1 = uVar2;
  }
  return uVar1;
}


