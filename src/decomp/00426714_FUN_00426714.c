/* 00426714 FUN_00426714 */

void FUN_00426714(undefined4 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  uint param3;
  uint param2;
  unsigned char __pad16[16]; unsigned char __frame[50];
#define local_210 (*( char * )( __frame + 0 ))
#define local_20f (*( char * )( __frame + 1 ))

  iVar2 = RobotState_GetWorkMode();
  if (((iVar2 != 2) && (*(char *)(param_2 + 8) == -0x80)) &&
     (iVar2 = RobotCfgTab_GetValid(), iVar2 != 0)) {
    FUN_004261f0(2);
  }
  bVar3 = transform_idx_to_module_type(param_2 + 8);
  param2 = (uint)bVar3;
  if (bVar3 < 0x21) {
    RobotState_ModuleStateUpdate(param2,*(undefined1 *)(param_2 + 0xf));
    iVar2 = RobotState_ModuleIsOnLine(param2);
    if (iVar2 == 0) {
      RobotState_ModuleOnlineAdd(param2);
      if (param2 < 0x21) {
        FUN_00426610(param2,param_2);
      }
    }
    else if ((*(char *)(param_2 + 4) == -1) && (*(char *)(param_2 + 5) == -1)) {
      FUN_0042614c(*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
                   *(byte *)(param_2 + 9) & 0x1f);
    }
    RobotState_ModuleCntSet(param2,0x32);
    iVar2 = camera_get_version();
    cVar1 = *(char *)(param_2 + 8);
    if (((iVar2 == 0) && (cVar1 == '\x06')) || (cVar1 == -0x80)) {
      *(undefined1 *)(param_2 + 0xf) = 0;
    }
    if ((cVar1 == '\x0e') && (*(char *)(param_2 + 0xf) == -0x50)) {
      *(undefined1 *)(param_2 + 0xf) = 0;
    }
    param3 = (uint)*(byte *)(param_2 + 0xf);
    if (param3 - 1 < 0x4f) {
      sprintf(&local_210,"module_idx:%d errno:%d",param2,param3);
      debug_log(4,&local_210);
    }
    else {
      module_state_errno_set(param2,param3);
      if (*(char *)(param_2 + 0xf) == '\0') {
        module_state_errno_fault_del(param2);
      }
      else {
        module_state_errno_fault_add();
      }
    }
    if (((*(char *)(param_2 + 8) == '\x0e') && ((*(byte *)(param_2 + 9) & 0xe0) == 0x20)) &&
       (((protocol_get_local_robo_info(&local_210), *(char *)(param_2 + 4) != local_210 ||
         (*(char *)(param_2 + 5) != local_20f)) && (param2 < 0x21)))) {
      FUN_00426610(param2,param_2);
    }
  }
  return;
}


