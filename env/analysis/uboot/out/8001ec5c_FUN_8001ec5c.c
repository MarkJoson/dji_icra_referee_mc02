/* 8001ec5c FUN_8001ec5c */

uint FUN_8001ec5c(char *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  char *local_20 [3];
  
  if (param_1 == (char *)0x0) {
    uVar2 = 0;
  }
  else {
    iVar3 = 4;
    uVar2 = 0;
    do {
      if (param_1 == (char *)0x0) {
        uVar1 = 0;
      }
      else {
        uVar1 = FUN_80022c74(param_1,local_20,10);
      }
      uVar2 = uVar1 & 0xff | uVar2 << 8;
      if (param_1 != (char *)0x0) {
        param_1 = local_20[0] + (*local_20[0] != '\0');
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return uVar2;
}


