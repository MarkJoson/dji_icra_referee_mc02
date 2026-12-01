/* 000100ec FUN_000100ec */

undefined4 FUN_000100ec(ushort *param_1)

{
  bool bVar1;
  int iVar2;
  ushort uVar3;
  char *pcVar4;
  int iVar5;
  
  iVar5 = _1;
  iVar2 = DAT_00013638 * 10;
  if (DAT_000136c4 == 0) {
    *(undefined2 *)(_1 + 0xaaa) = 0xaa;
    *(undefined2 *)(iVar5 + 0x554) = 0x55;
    *(undefined2 *)(iVar5 + 0xaaa) = 0x80;
    *(undefined2 *)(iVar5 + 0xaaa) = 0xaa;
    *(undefined2 *)(iVar5 + 0x554) = 0x55;
    uVar3 = 0x30;
  }
  else {
    *(undefined2 *)(_1 + 0xaaaa) = 0xaa;
    *(undefined2 *)(iVar5 + 0x5554) = 0x55;
    *(undefined2 *)(iVar5 + 0xaaaa) = 0x80;
    *(undefined2 *)(iVar5 + 0xaaaa) = 0xaa;
    *(undefined2 *)(iVar5 + 0x5554) = 0x55;
    uVar3 = 0x50;
  }
  *param_1 = uVar3;
  iVar5 = 0;
  do {
    __udelay(100);
    if (((*param_1 ^ *param_1) & 0x40) == 0) {
      if (*param_1 == 0xffff) {
        return 0;
      }
      if ((*param_1 & 0x20) == 0) {
        pcVar4 = "cfiamd: erase mismatch @ %p\n";
      }
      else {
        pcVar4 = "cfiamd: D5 erase timeout @ %p\n";
      }
      goto LAB_000101f0;
    }
    bVar1 = iVar5 <= iVar2;
    iVar5 = iVar5 + 1;
  } while (bVar1);
  pcVar4 = "cfiamd: erase timeout @ %p\n";
LAB_000101f0:
  printk(pcVar4,param_1);
  *param_1 = 0xf0;
  return 0x1d;
}


