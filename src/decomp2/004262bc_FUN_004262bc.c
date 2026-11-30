/* 004262bc FUN_004262bc */

void FUN_004262bc(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_30 [24];
  undefined4 local_18;
  undefined4 local_14;
  byte local_10;
  
  iVar1 = sysparam_get_robottype();
  if (iVar1 == 0x80) {
    local_10 = *(byte *)(param_2 + 0x17) & 3;
    local_14 = *(undefined4 *)(param_2 + 0x13);
    local_18 = *(undefined4 *)(param_2 + 0xf);
    protocol_sendcfg_receiver(auStack_30,0x93,0,0);
    protocol_send_v0(auStack_30,0x2002,&local_18,9);
  }
  return;
}


