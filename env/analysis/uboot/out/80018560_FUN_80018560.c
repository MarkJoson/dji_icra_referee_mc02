/* 80018560 FUN_80018560 */

undefined4 FUN_80018560(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)PTR_DAT_8002ad74;
  iVar1 = FUN_8001122c(&DAT_9f020000,0x9f02ffff);
  if (iVar1 == 0) {
    iVar1 = FUN_80017dc8(uVar2,&DAT_9f020000,0x10000);
    if (iVar1 == 0) {
      return 0;
    }
    FUN_80017ee0(iVar1);
  }
  return 1;
}


