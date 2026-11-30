/* 00425fb4 FUN_00425fb4 */

void FUN_00425fb4(undefined4 param_1,int param_2)

{
  undefined1 auStack_28 [24];
  undefined1 auStack_10 [8];
  
  wifi_get_mac(auStack_10);
  protocol_sendcfg_receiver
            (auStack_28,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_28,0x1404,auStack_10,6);
  return;
}


