/* 0041b408 FUN_0041b408 */

void FUN_0041b408(int param_1)

{
  char cVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 auStack_40 [24];
  undefined1 auStack_28 [12];
  unsigned char __pad16[16]; unsigned char __frame[4631];
#define local_1c (*( uint * )( __frame + 0 ))
#define local_18 (*( undefined1 * )( __frame + 4 ))
#define local_17 (*( undefined1 (*)[11] )( __frame + 5 ))

  local_18 = 0;
  CommonUiRefresh();
  iVar2 = UiPageGetEvent(param_1,4);
  if (iVar2 == 0) {
    return;
  }
  cVar1 = *(char *)(param_1 + 4);
  if (cVar1 == '\x02') {
    local_17[0] = 0xff;
    protocol_sendcfg_receiver(auStack_40,3,7,0x1f);
    protocol_sendcfg_attr(auStack_40,2,500,1,0);
    protocol_sendcfg_version(auStack_40,1);
    protocol_send(auStack_40,0x1206,local_17,1);
    puVar3 = TIPS_SETTING_SPEED_MON_ID_SUCCESS;
    uVar4 = 7000;
    uVar5 = 0;
  }
  else {
    if (cVar1 != '\x03') {
      if (cVar1 != '\x01') goto LAB_0041b6ac;
      module_state_errno_fault_get(auStack_28);
      if (((((((local_1c & 0x7fe) != 0) && (iVar2 = module_state_errno_get(1), iVar2 != 0x52)) &&
            (iVar2 = module_state_errno_get(2), iVar2 != 0x52)) &&
           ((iVar2 = module_state_errno_get(3), iVar2 != 0x52 &&
            (iVar2 = module_state_errno_get(4), iVar2 != 0x52)))) &&
          ((iVar2 = module_state_errno_get(5), iVar2 != 0x52 &&
           ((iVar2 = module_state_errno_get(6), iVar2 != 0x52 &&
            (iVar2 = module_state_errno_get(7), iVar2 != 0x52)))))) &&
         ((iVar2 = module_state_errno_get(8), iVar2 != 0x52 &&
          (iVar2 = module_state_errno_get(9), iVar2 != 0x52)))) {
        iVar2 = module_state_errno_get(10);
        uVar4 = 2000;
        if (iVar2 != 0x52) {
          puVar3 = TIPS_SETTING_ARMOR_CONFLICT;
          goto LAB_0041b69c;
        }
      }
      local_17[0] = 0xff;
      protocol_sendcfg_receiver(auStack_40,2,7,0x1f);
      protocol_sendcfg_attr(auStack_40,1,0,0,0);
      protocol_sendcfg_version(auStack_40,1);
      protocol_send(auStack_40,0x1005,local_17,1);
      UiTipsPic(param_1,TIPS_SETTING_ARMOR_ID_SUCCESS,&DAT_00446a8c,5000,1);
      armon_set_autoid_state(5);
      goto LAB_0041b6ac;
    }
    event_subscribe(ui_list_subs,0x1203,0x12,0,FUN_004163f0);
    protocol_sendcfg_receiver(auStack_40,3,7,0x1f);
    protocol_sendcfg_attr(auStack_40,2,500,1,0);
    protocol_sendcfg_version(auStack_40,1);
    protocol_send(auStack_40,0x1203,&local_18,1);
    puVar3 = TIPS_COMPASS_CALIBRATING;
    uVar4 = 5000;
LAB_0041b69c:
    uVar5 = 1;
  }
  UiTips(param_1,puVar3,uVar4,uVar5);
LAB_0041b6ac:
  UiPageCleanEvent(param_1,4);
  return;
}


