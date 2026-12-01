/* 00011af8 _31 */

void _31(int param_1)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  printk("DK::Remove client \n");
  piVar3 = &DAT_00013744;
  iVar1 = 0;
  while ((*piVar3 == -1 || (piVar3[-9] != param_1))) {
    iVar1 = iVar1 + 1;
    piVar3 = piVar3 + 0x27;
    if (iVar1 == 8) {
LAB_00011b94:
      printk("DK:: Invalid client in remove_client \n");
      return;
    }
  }
  puVar4 = &DAT_00013720 + iVar1 * 0x27;
  if (puVar4 != (undefined4 *)0x0) {
    uVar2 = (&DAT_000137b0)[iVar1 * 0x27];
    puVar5 = puVar4;
    for (uVar6 = 0; uVar6 < uVar2; uVar6 = uVar6 + 1) {
      __iounmap(puVar5[0x18]);
      __release_region(&iomem_resource,puVar5[0x12],puVar5[0x1e]);
      printk("DK::Free reg space phy=%lx vir=%lx \n",puVar5[0x12],puVar5[0x18]);
      uVar2 = (&DAT_000137b0)[iVar1 * 0x27];
      puVar5 = puVar5 + 1;
    }
    free_irq((&DAT_0001373c)[iVar1 * 0x27],puVar4);
    printk("DK::Free irq = %x \n",(&DAT_0001373c)[iVar1 * 0x27]);
    FUN_000115e0(puVar4);
    return;
  }
  goto LAB_00011b94;
}


