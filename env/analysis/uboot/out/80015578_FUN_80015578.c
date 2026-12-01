/* 80015578 FUN_80015578 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_80015578(void)

{
  int iVar1;
  code *pcVar2;
  undefined1 auStack_90 [128];
  
  if (_DAT_bf01ffe0 == 0x504c4c73) {
    FUN_800232a8(auStack_90,DAT_8002abb4 + -0x7ba0,0x9f010000,0x80800000,0x10000);
    iVar1 = FUN_8001c1f8(auStack_90,0);
    if (iVar1 < 0) {
      iVar1 = DAT_8002abb4 + -0x7bdc;
    }
    else {
      FUN_80022610(0x8080ffe0,0xff,0x1c);
      FUN_800232a8(auStack_90,DAT_8002abb4 + -0x7bb4,0x9f010000,0x10000,0x80800000,0x9f010000,
                   0x10000);
      iVar1 = FUN_8001c1f8(auStack_90,0);
      if (-1 < iVar1) {
        return 0;
      }
      iVar1 = DAT_8002abb4 + -0x7b88;
    }
    pcVar2 = (code *)PTR_FUN_8002abf8;
  }
  else {
    iVar1 = DAT_8002abb4 + -0x7a7c;
    pcVar2 = (code *)PTR_FUN_8002ad08;
  }
  (*pcVar2)(iVar1);
  return 1;
}


