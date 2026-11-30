/* 0042614c FUN_0042614c */

void FUN_0042614c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[65296];
#define local_10 (*( undefined4 * )( __frame + 0 ))
#define local_c (*( undefined1 * )( __frame + 4 ))
#define local_b (*( undefined1 * )( __frame + 5 ))

  protocol_sendcfg_receiver(auStack_28,param_1,param_2,param_3);
  local_c = sysparam_get_robottype();
  local_b = sysparam_get_robotid();
  protocol_send_v0(auStack_28,4,&local_c,2);
  iVar1 = sysparam_get_robotcolor();
  local_10 = 0;
  if (iVar1 == 1) {
    local_10 = 0xff000000;
  }
  else if (iVar1 == 2) {
    local_10 = 0xff00;
  }
  protocol_send_v0(auStack_28,5,&local_10,4);
  return;
}


