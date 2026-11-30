/* 0042ac10 FUN_0042ac10 */

void FUN_0042ac10(undefined4 param_1,int param_2)

{
  undefined1 auStack_20 [24];
  
  protocol_sendcfg_receiver
            (auStack_20,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_sendcfg_version(auStack_20,1);
  protocol_sendcfg_attr(auStack_20,5,1000,1,0);
  protocol_sendcfg_hook(auStack_20,ServerTestDownlinkRetryHook);
  protocol_sendcfg_ack_callback(auStack_20,ServerTestDownlinkRetryAckCallBack);
  protocol_send(auStack_20,0x101,param_2 + 0xf,
                (uint)*(byte *)(param_2 + 2) | (*(byte *)(param_2 + 1) & 0xf) << 8);
  return;
}


