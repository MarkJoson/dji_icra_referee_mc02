/* 00010444 _35 */

void _35(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short *psVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  ushort *puVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  
  if (DAT_00013648 == 1) {
    return;
  }
  DAT_00013648 = 0;
  DAT_0001364c = 0;
  DAT_00013628 = 0;
  DAT_00013668 = param_2;
  DAT_0001366c = param_3;
  DAT_00013670 = param_4;
  psVar1 = (short *)__ioremap(param_1,0x10000,0x200);
  _1 = psVar1;
  *psVar1 = 0xff;
  psVar1[0x55] = 0x98;
  printk("ptr is 0x%x\n",param_1);
  printk("flashPtr is 0x%x\n",psVar1);
  if ((((char)psVar1[0x10] == 'Q') && ((char)psVar1[0x11] == 'R')) && ((char)psVar1[0x12] == 'Y')) {
    DAT_00013636 = psVar1[0x14] << 8 | psVar1[0x13];
    DAT_000136c4 = 0;
  }
  else {
    *psVar1 = 0xff;
    psVar1[0x5555] = 0xaa;
    psVar1[0x2aaa] = 0x55;
    psVar1[0x5555] = 0x98;
    iVar2 = 0;
    if ((((char)psVar1[0x10] != 'Q') || (iVar2 = 0, (char)psVar1[0x11] != 'R')) ||
       (iVar2 = 0, (char)psVar1[0x12] != 'Y')) goto LAB_00010990;
    DAT_00013636 = 2;
    DAT_000136c4 = 1;
  }
  if (DAT_00013636 == 2) {
    DAT_00013674 = FUN_0001021c;
    DAT_00013678 = FUN_000100ec;
    DAT_0001367c = -0x10;
  }
  iVar2 = 0;
  if (DAT_00013674 != (code *)0x0) {
    DAT_00013628 = 1 << ((ushort)psVar1[0x27] & 0x1f);
    DAT_00013624 = *psVar1 << 8 | psVar1[1];
    DAT_00013640 = (uint)(psVar1[0x1d] != 0);
    uVar3 = 1 << ((ushort)psVar1[0x2a] & 0x1f);
    uVar4 = uVar3 & 0xffff;
    DAT_00013634 = (short)uVar3;
    if (2 < uVar4) {
      DAT_00013634 = (short)(uVar4 >> 1);
    }
    if (DAT_00013636 == 2) {
      if (DAT_00013634 == 1) {
        DAT_00013634 = 0x10;
      }
      DAT_0001364c = (uint)(psVar1[((uint)(ushort)psVar1[0x16] << 8 | (uint)(ushort)psVar1[0x15]) +
                                   0xf] == 3);
    }
    printk("cfi.size is 0x%x\n",DAT_00013628,psVar1[0x2b]);
    printk("cfi.type is 0x%x\n",DAT_00013624);
    printk("cfi.vpp is 0x%x\n",DAT_00013640);
    printk("cfi.wb is 0x%x\n",DAT_00013634);
    printk("cfi.top is 0x%x\n",DAT_0001364c);
    DAT_00013638 = (1 << ((ushort)psVar1[0x21] & 0x1f)) << ((ushort)psVar1[0x25] & 0x1f);
    DAT_0001363c = (1 << ((ushort)psVar1[0x1f] & 0x1f)) << ((ushort)psVar1[0x23] & 0x1f);
    printk("cfi.eraseTimeoutMs is 0x%x\n");
    printk("cfi.writeTimeoutUs is 0x%x\n",DAT_0001363c);
    DAT_00013680 = (uint)(ushort)psVar1[0x2c];
    DAT_0001362c = 0;
    printk("cfi.bBlocks is 0x%x\n");
    puVar5 = (ushort *)(psVar1 + 0x2d);
    if (DAT_0001364c == 0) {
      puVar7 = &DAT_00013684;
      for (uVar3 = 0; uVar3 < DAT_00013680; uVar3 = uVar3 + 1) {
        puVar7[8] = ((uint)puVar5[1] << 8 | (uint)*puVar5) + 1;
        uVar4 = ((uint)puVar5[3] << 8 | (uint)puVar5[2]) << 8;
        *puVar7 = uVar4;
        if (DAT_0001362c < uVar4) {
          DAT_0001362c = uVar4;
        }
        printk("i is %x, cfi.ebNum is 0x%x\n",uVar3);
        printk("i is %x, cfi.ebSize is 0x%x\n",uVar3,*puVar7);
        puVar7 = puVar7 + 1;
        puVar5 = puVar5 + 4;
      }
    }
    else {
      iVar2 = DAT_00013680 * 4;
      iVar6 = 0;
      uVar3 = DAT_00013680;
      while (uVar3 = uVar3 - 1, -1 < (int)uVar3) {
        iVar8 = iVar6 + iVar2;
        *(uint *)((int)&_1 + iVar8 + 0x80) = ((uint)puVar5[1] << 8 | (uint)*puVar5) + 1;
        uVar4 = ((uint)puVar5[3] << 8 | (uint)puVar5[2]) << 8;
        *(uint *)((int)&_1 + iVar8 + 0x60) = uVar4;
        if (DAT_0001362c < uVar4) {
          DAT_0001362c = uVar4;
        }
        puVar5 = puVar5 + 4;
        iVar6 = iVar6 + -4;
      }
    }
    printk("ptr is 0x%x\n",param_1);
    printk("cfi.base is 0x%x\n",DAT_00013628);
    printk("cfi.blockSize is 0x%x\n",DAT_0001362c);
    iVar8 = DAT_00013680 - 1;
    iVar6 = DAT_00013680 + 0x17;
    param_1 = param_1 + (DAT_00013628 - *(int *)(&DAT_00013624 + iVar6 * 2));
    iVar2 = __ioremap(param_1,*(int *)(&DAT_00013624 + iVar6 * 2),0x200);
    printk("base is 0x%x\n",param_1);
    printk("basePtr is 0x%x\n",iVar2);
    printk("off is 0x%x\n",iVar8);
    DAT_00013658 = iVar2 + 0x1000;
    DAT_0001365c = 0;
    DAT_00013660 = 0x1000;
    DAT_00013664 = 0x1000;
    DAT_00013650 = iVar2;
    DAT_00013654 = iVar2;
    printk("i=0:fPtr=0x%x:fS=0x%x:ebSize=0x%x\n",iVar2,0,*(undefined4 *)(&DAT_00013624 + iVar6 * 2))
    ;
    printk("i=1:fPtr=0x%x:fS=0x%x:ebSize=0x%x\n",DAT_00013654,DAT_00013660,
           *(undefined4 *)(&DAT_00013624 + iVar6 * 2));
    printk("i=2:fPtr=0x%x:fS=0x%x:ebSize=0x%x\n",DAT_00013658,DAT_00013664,
           *(undefined4 *)(&DAT_00013624 + iVar6 * 2));
    *psVar1 = (short)DAT_0001367c;
    iVar2 = 1;
  }
LAB_00010990:
  if (iVar2 == 0) {
    DAT_00013648 = iVar2;
    printk("\r\nCould not find flash device!\r\n");
    return;
  }
  if (DAT_0001364c == 1) {
    DAT_00013630 = DAT_00013628 -
                   *(int *)(&DAT_00013624 + (DAT_00013680 + 0x17) * 2) *
                   *(int *)(&DAT_00013624 + (DAT_00013680 + 0x1f) * 2);
  }
  else {
    DAT_00013630 = ((DAT_00013628 - DAT_0001365c) - DAT_00013660) - DAT_00013664;
  }
  DAT_00013648 = iVar2;
  DAT_00013644 = 1;
  return;
}


