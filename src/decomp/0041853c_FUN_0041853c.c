/* 0041853c FUN_0041853c */

void FUN_0041853c(undefined4 param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  printf("@@ type:%d id:%d msgSize:%d\r\n",(uint)*(byte *)(param_2 + 8),
         *(byte *)(param_2 + 9) & 0x1f,param_3);
  if ((*(byte *)(param_2 + 8) == DAT_0048af5c) &&
     (uVar2 = *(byte *)(param_2 + 9) & 0x1f, uVar2 < 0x10)) {
    uVar1 = *(uint *)(param_2 + 0x13);
    (&DAT_0048af60)[uVar2] =
         uVar1 << 0x18 | uVar1 >> 0x18 | uVar1 >> 8 & 0xff00 | (uVar1 & 0xff00) << 8;
  }
  return;
}


