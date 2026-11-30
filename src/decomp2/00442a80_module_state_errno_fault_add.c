/* 00442a80 module_state_errno_fault_add */

void module_state_errno_fault_add(undefined1 param_1)

{
  uint uVar1;
  uint uVar2;
  uint extraout_v1;
  undefined8 uVar3;
  
  uVar2 = DAT_01897f94;
  uVar1 = DAT_01897f90;
  __lshrdi3(DAT_01897f90,DAT_01897f94,param_1);
  if ((extraout_v1 & 1) == 0) {
    module_state_errno_fault = module_state_errno_fault + '\x01';
  }
  uVar3 = __ashldi3(0,1,param_1);
  DAT_01897f94 = (uint)uVar3 | uVar2;
  DAT_01897f90 = (uint)((ulonglong)uVar3 >> 0x20) | uVar1;
  return;
}


