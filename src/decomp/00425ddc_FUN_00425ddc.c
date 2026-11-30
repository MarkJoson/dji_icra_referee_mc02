/* 00425ddc FUN_00425ddc */

void FUN_00425ddc(undefined4 param_1,int param_2)

{
  undefined1 auStack_38 [24];
  undefined1 auStack_20 [24];
  
  sysparam_get_mark_timestamp(auStack_20);
  protocol_sendcfg_receiver
            (auStack_38,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_38,0x33,auStack_20,0x15);
  return;
}


