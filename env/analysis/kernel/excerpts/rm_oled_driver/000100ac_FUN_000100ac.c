/* 000100ac FUN_000100ac */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_000100ac(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = __request_region(&iomem_resource,0x1804006c,8,"gpiofuncreg",0);
  if (iVar1 == 0) {
    uVar2 = 0xffffffea;
  }
  else {
    DAT_000115f4 = &DAT_b804006c;
    _DAT_b804006c = 0x42;
    if (param_1 == 0) {
      _DAT_b804006c = 0x40;
    }
    __iounmap(&DAT_b804006c);
    __release_region(&iomem_resource,0x1804006c,8);
    uVar2 = 0;
  }
  return uVar2;
}


