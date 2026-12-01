/* 00401560 FUN_00401560 */

void FUN_00401560(undefined1 param_1,char param_2,byte param_3,undefined1 param_4,undefined1 param_5
                 ,undefined2 param_6,void *param_7,ushort param_8)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  short sVar4;
  uint __n;
  
  __n = (uint)param_8;
  sVar4 = *(short *)PTR_DAT_00401634 + 1;
  *(short *)PTR_DAT_00401634 = sVar4;
  puVar1 = PTR_DAT_00401638;
  *PTR_DAT_00401638 = 0x5a;
  uVar2 = *(uint *)puVar1 & DAT_0040163c;
  puVar1[5] = param_4;
  *(uint *)puVar1 = uVar2 | ((__n & 0xff) << 8 | (uint)(param_8 >> 8)) << 8;
  puVar1[4] = (char)((ushort)sVar4 >> 8);
  puVar1[3] = (char)sVar4;
  puVar1[9] = 1;
  puVar1[6] = param_5;
  puVar1[10] = puVar1[10] & 0x1f;
  iVar3 = FUN_004063c0();
  puVar1[10] = puVar1[10] & 0xe0 | *(byte *)(iVar3 + 8) & 0x1f;
  puVar1[7] = param_1;
  puVar1[8] = param_2 << 5 | param_3 & 0x1f;
  puVar1[0xb] = (char)param_6;
  puVar1[0xc] = (char)((ushort)param_6 >> 8);
  FUN_00401a00(puVar1,0xe);
  memcpy(PTR_DAT_00401640,param_7,__n);
  FUN_00401aa8(puVar1,__n + 0x10);
  if (*(code **)PTR_DAT_00401644 != (code *)0x0) {
    (**(code **)PTR_DAT_00401644)(puVar1,__n + 0x10 & 0xffff);
  }
  return;
}


