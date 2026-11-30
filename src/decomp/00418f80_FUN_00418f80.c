/* 00418f80 FUN_00418f80 */

void FUN_00418f80(int param_1)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[4630];
#define local_10 (*( undefined1 * )( __frame + 0 ))
#define local_f (*( undefined1 (*)[7] )( __frame + 1 ))

  local_f[0] = 0;
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    return;
  }
  if (*(char *)(param_1 + 4) == '\x01') {
    event_subscribe(ui_list_subs,0x1203,0x12,0,FUN_004163f0);
    protocol_sendcfg_receiver(auStack_28,3,7,0x1f);
    protocol_sendcfg_attr(auStack_28,2,500,1,0);
    protocol_sendcfg_version(auStack_28,1);
    protocol_send(auStack_28,0x1203,local_f,1);
    puVar2 = TIPS_COMPASS_CALIBRATING;
    uVar3 = 5000;
    uVar4 = 1;
  }
  else {
    if (*(char *)(param_1 + 4) != '\x02') goto LAB_004190c0;
    local_10 = 0xff;
    protocol_sendcfg_receiver(auStack_28,3,7,0x1f);
    protocol_sendcfg_attr(auStack_28,2,500,1,0);
    protocol_sendcfg_version(auStack_28,1);
    protocol_send(auStack_28,0x1206,&local_10,1);
    puVar2 = TIPS_SETTING_SPEED_MON_ID_SUCCESS;
    uVar3 = 7000;
    uVar4 = 0;
  }
  UiTips(param_1,puVar2,uVar3,uVar4);
LAB_004190c0:
  UiPageCleanEvent(param_1,4);
  return;
}


