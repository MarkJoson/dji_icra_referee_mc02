/* 0001021c FUN_0001021c */

undefined4 FUN_0001021c(undefined2 *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  ushort uVar4;
  char *pcVar5;
  int iVar6;
  ushort *puVar7;
  int iVar8;
  
  iVar2 = DAT_0001363c;
  iVar1 = _1;
  iVar8 = 0;
  do {
    if (param_4 <= iVar8) {
      return 0;
    }
    iVar6 = param_2 + iVar8 >> 1;
    iVar3 = iVar8 + 1;
    if ((param_2 + iVar8 & 1U) == 0) {
      if (iVar3 < param_4) {
        uVar4 = (ushort)*(byte *)(param_3 + iVar3);
        iVar3 = iVar8 + 2;
      }
      else {
        uVar4 = param_1[iVar6] & 0xff;
      }
      uVar4 = uVar4 | (ushort)*(byte *)(param_3 + iVar8) << 8;
    }
    else {
      uVar4 = param_1[iVar6] & 0xff00 | (ushort)*(byte *)(param_3 + iVar8);
    }
    if (DAT_000136c4 == 0) {
      *(undefined2 *)(iVar1 + 0xaaa) = 0xaa;
      *(undefined2 *)(iVar1 + 0x554) = 0x55;
      *(undefined2 *)(iVar1 + 0xaaa) = 0xa0;
    }
    else {
      *(undefined2 *)(iVar1 + 0xaaaa) = 0xaa;
      *(undefined2 *)(iVar1 + 0x5554) = 0x55;
      *(undefined2 *)(iVar1 + 0xaaaa) = 0xa0;
    }
    puVar7 = param_1 + iVar6;
    *puVar7 = uVar4;
    iVar8 = 0;
    while (__udelay(1), ((*puVar7 ^ *puVar7) & 0x40) != 0) {
      if (iVar2 < iVar8) {
        printk("cfiamd: write timeout @ %p\n",(int)param_1 + iVar3 + param_2);
        *param_1 = 0xf0;
        iVar8 = iVar8 + 1;
      }
      else {
        iVar8 = iVar8 + 1;
      }
    }
    iVar8 = iVar3;
  } while (*puVar7 == uVar4);
  if ((*puVar7 & 0x20) == 0) {
    pcVar5 = "mismatch";
  }
  else {
    pcVar5 = "D5 timeout";
  }
  printk("cfiamd: write %s @ %p (%x != %x)\n",pcVar5,(int)param_1 + param_2 + iVar3,
         param_1[param_2 + iVar3],uVar4);
  *param_1 = 0xf0;
  return 0x1d;
}


