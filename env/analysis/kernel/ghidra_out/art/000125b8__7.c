/* 000125b8 _7 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * _7(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  
  if (param_1 == 0) {
    pcVar5 = "DK::Illegal pointer passed to copyEvent!\n";
  }
  else {
    puVar1 = (undefined4 *)kmem_cache_alloc(_DAT_00014070,0x20);
    if (puVar1 != (undefined4 *)0x0) {
      puVar1[4] = *(undefined4 *)(param_1 + 0x10);
      puVar1[5] = *(undefined4 *)(param_1 + 0x14);
      puVar1[6] = *(undefined4 *)(param_1 + 0x18);
      puVar1[7] = *(undefined4 *)(param_1 + 0x1c);
      uVar2 = *(undefined4 *)(param_1 + 0x20);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[8] = uVar2;
      iVar3 = 0;
      do {
        iVar4 = iVar3 + 4;
        *(undefined4 *)((int)puVar1 + iVar3 + 0x24) = *(undefined4 *)(param_1 + iVar3 + 0x24);
        iVar3 = iVar4;
      } while (iVar4 != 0x18);
      puVar1[2] = *(undefined4 *)(param_1 + 8);
      puVar1[3] = *(undefined4 *)(param_1 + 0xc);
      return puVar1;
    }
    pcVar5 = "Error: Unable to allocate memory for new event!\n";
  }
  printk(pcVar5);
  return (undefined4 *)0x0;
}


