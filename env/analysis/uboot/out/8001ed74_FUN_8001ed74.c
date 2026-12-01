/* 8001ed74 FUN_8001ed74 */

undefined2 FUN_8001ed74(char *param_1)

{
  undefined2 uVar1;
  
  if (param_1 == (char *)0x0) {
    return 0xfff;
  }
  uVar1 = 0xfff;
  if ((byte)(*param_1 - 0x30U) < 10) {
    uVar1 = FUN_80022c74(param_1,0,10);
  }
  return uVar1;
}


