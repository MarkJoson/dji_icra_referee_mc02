/* 0042fe70 FUN_0042fe70 */

void FUN_0042fe70(void)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined1 auStack_218 [256];
  char acStack_118 [256];
  
  FUN_0042fd50(auStack_218,DAT_00492208,DAT_00492204);
  uVar3 = 0;
  FUN_0042fde0(acStack_118,DAT_00492208,DAT_00492204);
  system(acStack_118);
  bVar1 = true;
  do {
    if (bVar1) {
      uVar3 = uVar3 + 1;
    }
    else {
      iVar2 = get_popen_result(auStack_218,acStack_118,0x100,0);
      uVar3 = 0;
      if (iVar2 == 0) {
        system("killall ntpd");
        FUN_0042fde0(acStack_118,DAT_00492208,DAT_00492204);
        system(acStack_118);
      }
    }
    if (DAT_0049220c != '\0') {
      system("killall ntpd");
      FUN_0042fde0(acStack_118,DAT_00492208,DAT_00492204);
      system(acStack_118);
      FUN_0042fd50(auStack_218,DAT_00492208,DAT_00492204);
      DAT_0049220c = '\0';
    }
    sleep(1);
    bVar1 = uVar3 < 0xb;
  } while( true );
}


