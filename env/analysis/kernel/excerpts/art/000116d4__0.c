/* 000116d4 _0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4
_0(undefined4 param_1,undefined4 *param_2,undefined4 *param_3,undefined4 param_4,int param_5,
  uint param_6,int param_7)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint *puVar4;
  undefined4 *puVar5;
  undefined *puVar6;
  uint *puVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  int iVar12;
  int local_48 [6];
  int *local_30;
  
  while( true ) {
    iVar9 = param_6 * 0x9c;
    if (7 < param_6) {
      printk("DK:: Only %d clients supported \n",8);
      return 0xffffffff;
    }
    puVar2 = &DAT_00013720 + param_6 * 0x27;
    if ((&DAT_00013744)[param_6 * 0x27] == -1) break;
    param_6 = param_6 + 1;
  }
  printk("DK::Add client %d \n",param_6);
  FUN_000115e0(puVar2);
  iVar10 = 0;
  iVar12 = 0;
LAB_00011780:
  if (iVar12 != param_5) {
    if (param_7 != 0) goto LAB_00011778;
    iVar1 = __ioremap(*(undefined4 *)((int)param_2 + iVar10),*(undefined4 *)((int)param_3 + iVar10),
                      0x200);
    *(int *)((int)local_48 + iVar10) = iVar1;
    if (iVar1 != 0) goto LAB_00011778;
    free_irq(param_4,puVar2);
    for (iVar9 = 0; iVar9 != param_5; iVar9 = iVar9 + 1) {
      __iounmap(local_48[iVar9]);
    }
    puVar6 = &_LC1;
    goto LAB_00011974;
  }
  iVar10 = request_threaded_irq(param_4,_14,0,0x80,"linuxdk",puVar2);
  if (iVar10 == 0) {
    for (iVar10 = 0; iVar10 != param_5; iVar10 = iVar10 + 1) {
      printk("DK::Reg phy addr = %lx vir Addr = %lx \n",param_2[iVar10],local_48[iVar10]);
    }
    printk("DK::Irq = %x \n",param_4);
    iVar10 = (&DAT_00013700)[param_6];
    if (iVar10 == 0) {
      if (param_7 == 0) {
        local_30 = &DAT_00013700 + param_6;
        iVar10 = __get_free_pages(0xd1,9);
        *local_30 = iVar10;
      }
      if ((&DAT_00013700)[param_6] == 0) {
        iVar9 = 0;
        for (iVar10 = 0; iVar10 != param_5; iVar10 = iVar10 + 1) {
          __iounmap(*(undefined4 *)((int)local_48 + iVar9));
          free_irq(param_4,puVar2);
          puVar5 = (undefined4 *)((int)param_2 + iVar9);
          puVar3 = (undefined4 *)((int)param_3 + iVar9);
          iVar9 = iVar9 + 4;
          __release_region(&iomem_resource,*puVar5,*puVar3);
        }
        puVar6 = &_LC6;
        goto LAB_00011974;
      }
      puVar4 = (uint *)(_mem_map + ((&DAT_00013700)[param_6] + 0x80000000 >> 0xc) * 0x20);
      (&DAT_000136e0)[param_6] = 9;
      puVar7 = puVar4 + 0x1000;
      do {
        *puVar4 = *puVar4 & 0xfffffbff | 0x400;
        puVar4 = puVar4 + 8;
        iVar10 = 0x200000;
      } while (puVar4 != puVar7);
      pcVar8 = "DK::Allocated 0x%x bytes memory \n";
    }
    else {
      pcVar8 = "DK::Using memory already allocated at %lx \n";
    }
    printk(pcVar8,iVar10);
    local_30 = (int *)((&DAT_00013700)[param_6] + -0x80000000);
    printk("DK::memory vir Addr = %lx phy Addr = %lx \n",(&DAT_00013700)[param_6],local_30);
    *puVar2 = param_1;
    for (iVar10 = 0; iVar10 != param_5 << 2; iVar10 = iVar10 + 4) {
      puVar2[0x12] = *(undefined4 *)((int)param_2 + iVar10);
      puVar2[0x18] = *(undefined4 *)((int)local_48 + iVar10);
      puVar2[0x1e] = *(undefined4 *)((int)param_3 + iVar10);
      puVar2 = puVar2 + 1;
    }
    *(undefined4 *)(&DAT_00013724 + iVar9) = *param_2;
    *(int *)(&DAT_00013728 + iVar9) = local_48[0];
    uVar11 = *param_3;
    (&DAT_000137b0)[param_6 * 0x27] = param_5;
    *(int **)(&DAT_00013730 + iVar9) = local_30;
    *(undefined4 *)(&DAT_0001372c + iVar9) = uVar11;
    uVar11 = (&DAT_00013700)[param_6];
    (&DAT_0001373c)[param_6 * 0x27] = param_4;
    (&DAT_00013744)[param_6 * 0x27] = param_6;
    *(undefined4 *)(&DAT_00013734 + iVar9) = uVar11;
    *(undefined4 *)(&DAT_00013738 + iVar9) = 0x200000;
    *(uint *)(&DAT_000137b4 + iVar9) = (uint)(byte)(&DAT_000137b4)[iVar9];
    uVar11 = 0;
  }
  else {
    iVar9 = 0;
    for (iVar10 = 0; iVar10 != param_5; iVar10 = iVar10 + 1) {
      __iounmap(*(undefined4 *)((int)local_48 + iVar9));
      puVar3 = (undefined4 *)((int)param_2 + iVar9);
      puVar2 = (undefined4 *)((int)param_3 + iVar9);
      iVar9 = iVar9 + 4;
      __release_region(&iomem_resource,*puVar3,*puVar2);
    }
    puVar6 = &_LC3;
LAB_00011974:
    uVar11 = 0xffffffff;
    printk(puVar6);
  }
  return uVar11;
LAB_00011778:
  iVar12 = iVar12 + 1;
  iVar10 = iVar10 + 4;
  goto LAB_00011780;
}


