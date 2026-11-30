/* 00426c08 FUN_00426c08 */

void FUN_00426c08(undefined4 param_1,int param_2)

{
  int iVar1;
  
  if ((*(char *)(param_2 + 0x20) != '\0') && (DAT_00491681 == '\0')) {
    DAT_00491681 = '\x01';
    event_unsubscribe(&DAT_0049168c,0x1600);
    event_unsubscribe(&DAT_0049168c,0x20000003);
    prepare_work_mode(1);
  }
  iVar1 = RobotState_GetArea();
  if ((((iVar1 == 1) && ((*(byte *)(param_2 + 9) & 0xe0) == 0x20)) &&
      (*(char *)(param_2 + 0x21) == '\x03')) &&
     (DAT_00491684 = DAT_00491684 + 1, DAT_00491684 == 0x32)) {
    FUN_00425ca0(1);
    DAT_00491684 = 0;
  }
  return;
}


