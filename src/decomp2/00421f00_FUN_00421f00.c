/* 00421f00 FUN_00421f00 */

void FUN_00421f00(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  event_subscriber_init(&DAT_00491374,0);
  event_subscribe(&DAT_00491374,0x1600,0x19,1,0);
  event_subscribe(&DAT_00491374,0x1000,0x1a,6,0);
  event_subscribe(&DAT_00491374,0x20000001,4,2,0);
  event_subscribe(&DAT_00491374,0x20000002,8,2,0);
  event_unsubscribe(&DAT_00491374,0x1600);
  event_unsubscribe(&DAT_00491374,0x1000);
  iVar3 = 0;
  event_unsubscribe(&DAT_00491374,0x20000001);
  iVar4 = 0;
  iVar2 = 0;
  event_unsubscribe(&DAT_00491374,0x20000002);
  do {
    iVar1 = RobotState_GetWorkMode();
    if (iVar2 == iVar1) {
      if (iVar2 == 3) {
LAB_004220ec:
        iVar1 = get_systemtime_ms(1);
        if (2000 < (uint)(iVar1 - iVar4)) {
          iVar1 = GameState_GetCurHP();
          if (0 < iVar1) {
            enterDeadState();
            GameState_SetCurHP(0);
            power_mgr_config(0,1);
            power_mgr_config(1,1);
            power_mgr_config(2,1);
          }
        }
      }
    }
    else {
      iVar2 = iVar1;
      if (iVar1 == 1) {
        event_subscriber_init(&DAT_00491374,0);
        event_subscribe(&DAT_00491374,0x1600,0x19,0,FUN_00421ce0);
        event_subscribe(&DAT_00491374,0x1000,0x1a,0,FUN_00421e38);
        event_subscribe(&DAT_00491374,0x20000001,4,0,FUN_00421d90);
        event_subscribe(&DAT_00491374,0x20000002,8,0,FUN_00421ce8);
        enterLiveState();
      }
      else {
        event_unsubscribe(&DAT_00491374,0x1600);
        event_unsubscribe(&DAT_00491374,0x1000);
        event_unsubscribe(&DAT_00491374,0x20000001);
        event_unsubscribe(&DAT_00491374,0x20000002);
        if (iVar1 == 3) {
          iVar4 = get_systemtime_ms(1);
          iVar2 = 3;
          goto LAB_004220ec;
        }
      }
    }
    event_msg_process(&DAT_00491374);
    iVar1 = GameState_GetCurHP();
    if (iVar1 == 0) {
      if (((iVar3 != 0) && (iVar3 = RobotState_GetWorkMode(), iVar3 != 0)) &&
         (iVar3 = RobotCfgTab_GetValid(), iVar3 == 0)) {
        enterDeadState();
      }
    }
    else if (((iVar3 == 0) && (iVar3 = RobotState_GetWorkMode(), iVar3 != 0)) &&
            (iVar3 = RobotCfgTab_GetValid(), iVar3 == 0)) {
      enterLiveState();
    }
    iVar3 = GameState_GetCurHP();
    sleepms(0x14);
  } while( true );
}


