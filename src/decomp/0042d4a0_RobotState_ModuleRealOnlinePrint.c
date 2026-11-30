/* 0042d4a0 RobotState_ModuleRealOnlinePrint */

void RobotState_ModuleRealOnlinePrint(void)

{
  uint extraout_v1;
  uint extraout_v1_00;
  char *__format;
  int iVar1;
  undefined **ppuVar2;
  undefined1 auStack_28 [8];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_20 (*( undefined4 * )( __frame + 0 ))
#define local_1c (*( undefined4 * )( __frame + 4 ))

  ppuVar2 = &PTR_COMM_MODULE_LIGHTIND_0044aba4;
  iVar1 = 0;
  RobotState_ModuleGetRealOffline(auStack_28);
  do {
    __lshrdi3(DAT_00491e30,DAT_00491e34,iVar1);
    if ((extraout_v1 & 1) != 0) {
      __lshrdi3(local_20,local_1c,iVar1);
      __format = "%-12s Offline !\r\n";
      if ((extraout_v1_00 & 1) == 0) {
        __format = "%-12s Online\r\n";
      }
      printf(__format,*ppuVar2);
    }
    iVar1 = iVar1 + 1;
    ppuVar2 = ppuVar2 + 1;
  } while (iVar1 != 0x21);
  puts("\r");
  return;
}


