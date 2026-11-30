/* 004234b4 FUN_004234b4 */

/* WARNING: Removing unreachable block (ram,0x004234d4) */

void FUN_004234b4(void)

{
  int iVar1;
  undefined1 auStack_28 [24];
  
  if (DAT_0049166c % 10 != 0) goto LAB_004235b8;
  iVar1 = sysparam_get_robottype();
  if (iVar1 == 5) {
    iVar1 = RobotState_GetWorkMode();
    if ((iVar1 == 2) || (DAT_00491390 != '\x02')) {
LAB_0042353c:
      DAT_00491390 = '\x02';
    }
    else {
      DAT_00491390 = '\0';
    }
  }
  else {
    iVar1 = get_ext_speed_mon_en();
    if (iVar1 != 0) goto LAB_0042353c;
    DAT_00491390 = '\0';
  }
  protocol_sendcfg_receiver(auStack_28,3,0,0);
  FUN_004222e4(auStack_28,DAT_004913c4,DAT_00491390);
  protocol_sendcfg_receiver(auStack_28,3,1,1);
  FUN_004222e4(auStack_28,DAT_004913c4,DAT_00491390);
  protocol_sendcfg_receiver(auStack_28,3,0,2);
  FUN_004222e4(auStack_28,DAT_004913c4,DAT_00491390);
LAB_004235b8:
  DAT_0049166c = DAT_0049166c + 1;
  if (DAT_0049166c == -1) {
    DAT_0049166c = 1;
  }
  return;
}


