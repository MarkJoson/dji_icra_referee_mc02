/* 80021b50 FUN_80021b50 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80021b50(void)

{
  int iVar1;
  int iVar2;
  int in_k0;
  uint uVar3;
  
  iVar1 = FUN_80020720();
  if (iVar1 == 1) {
    iVar1 = *(int *)(in_k0 + 8);
    iVar2 = 5000000;
  }
  else {
    iVar1 = *(int *)(in_k0 + 8);
    iVar2 = 0x2faf08;
  }
  uVar3 = (uint)((*(int *)(in_k0 + 8) + iVar2) * 8) / (uint)(iVar1 << 4);
  if (iVar1 << 4 == 0) {
    trap(7);
  }
  _DAT_b8020000 = uVar3 & 0xff;
  _DAT_b8020004 = (uVar3 & 0xffff) >> 8;
  _DAT_b802000c = _DAT_b802000c & 0xffffff7f;
  return;
}


