/* 00011c40 _3 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void _3(void)

{
  int iVar1;
  uint *puVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  uint *puVar6;
  int iVar7;
  
  piVar4 = &DAT_00013744;
  piVar5 = &DAT_00013700;
  puVar6 = &DAT_000136e0;
  do {
    if (*piVar4 != -1) {
      _31(piVar4[-9]);
      *piVar4 = -1;
    }
    if (*piVar5 != 0) {
      printk("DK::Freeing memory at %lx \n");
      uVar3 = *puVar6;
      iVar7 = _mem_map + (*piVar5 + 0x80000000U >> 0xc) * 0x20;
      printk("page order=%d\n");
      for (iVar1 = 0; iVar1 != 1 << (uVar3 & 0x1f); iVar1 = iVar1 + 1) {
        puVar2 = (uint *)(iVar7 + iVar1 * 0x20);
        *puVar2 = *puVar2 & 0xfffffbff;
      }
      free_pages(*piVar5,8);
      *piVar5 = 0;
    }
    piVar4 = piVar4 + 0x27;
    piVar5 = piVar5 + 1;
    puVar6 = puVar6 + 1;
  } while (piVar4 != (int *)0x13c24);
  return;
}


