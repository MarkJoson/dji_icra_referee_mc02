/* 0041b208 FUN_0041b208 */

void FUN_0041b208(int param_1)

{
  int iVar1;
  byte bVar2;
  undefined1 auStack_40 [24];
  undefined1 auStack_28 [12];
  unsigned char __pad16[16]; unsigned char __frame[2062];
#define local_1c (*( uint * )( __frame + 0 ))
#define local_18 (*( byte (*)[12] )( __frame + 4 ))

  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    return;
  }
  local_18[0] = *(byte *)(param_1 + 4);
  module_state_errno_fault_get(auStack_28);
  if ((((((local_1c & 0x7fe) != 0) && (iVar1 = module_state_errno_get(1), iVar1 != 0x52)) &&
       (iVar1 = module_state_errno_get(2), iVar1 != 0x52)) &&
      ((((iVar1 = module_state_errno_get(3), iVar1 != 0x52 &&
         (iVar1 = module_state_errno_get(4), iVar1 != 0x52)) &&
        ((iVar1 = module_state_errno_get(5), iVar1 != 0x52 &&
         ((iVar1 = module_state_errno_get(6), iVar1 != 0x52 &&
          (iVar1 = module_state_errno_get(7), iVar1 != 0x52)))))) &&
       (iVar1 = module_state_errno_get(8), iVar1 != 0x52)))) &&
     (((iVar1 = module_state_errno_get(9), iVar1 != 0x52 &&
       (iVar1 = module_state_errno_get(10), iVar1 != 0x52)) && (local_18[0] == 1)))) {
    UiTips(param_1,TIPS_SETTING_ARMOR_CONFLICT,2000,1);
    goto LAB_0041b3ec;
  }
  if (local_18[0] == 1) {
    bVar2 = 0xff;
LAB_0041b344:
    local_18[0] = bVar2;
  }
  else {
    bVar2 = local_18[0] - 2;
    if (1 < local_18[0]) goto LAB_0041b344;
  }
  protocol_sendcfg_receiver(auStack_40,2,7,0x1f);
  protocol_sendcfg_attr(auStack_40,1,0,0,0);
  protocol_sendcfg_version(auStack_40,1);
  protocol_send(auStack_40,0x1005,local_18,1);
  if (local_18[0] == 0xff) {
    UiTipsPic(param_1,TIPS_SETTING_ARMOR_ID_SUCCESS,&DAT_00446a8c,5000,1);
  }
  else {
    UiTips(param_1,TIPS_SETTING_ARMOR_ID_SUCCESS,2000,1);
  }
  armon_set_autoid_state(5);
LAB_0041b3ec:
  UiPageCleanEvent(param_1,4);
  return;
}


