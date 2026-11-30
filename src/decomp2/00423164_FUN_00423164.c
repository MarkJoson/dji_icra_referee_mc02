/* 00423164 FUN_00423164 */

void FUN_00423164(void)

{
  int iVar1;
  undefined1 auStack_20 [24];
  
  iVar1 = sysparam_get_robottype();
  if (iVar1 == 0x80) {
    protocol_sendcfg_receiver(auStack_20,2,7,0x1f);
    if (DAT_0049165c < 3) {
      FUN_004222e4(auStack_20,LIGHT_PURPLE,1);
    }
    DAT_0049165c = DAT_0049165c + 1;
    if (DAT_0049165c == 0xffffffff) {
      DAT_0049165c = 1;
    }
  }
  else {
    FUN_0042308c();
  }
  return;
}


