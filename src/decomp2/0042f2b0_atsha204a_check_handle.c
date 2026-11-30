/* 0042f2b0 atsha204a_check_handle */

void atsha204a_check_handle(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined1 auStack_28 [24];
  undefined1 local_10 [8];
  
  local_10[0] = 1;
  iVar1 = atsha204a_watchdog();
  if (iVar1 == 0) {
    local_10[0] = 0;
  }
  protocol_sendcfg_receiver
            (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_28,0x140f,local_10,1);
  return;
}


