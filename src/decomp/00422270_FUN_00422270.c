/* 00422270 FUN_00422270 */

void FUN_00422270(undefined4 param_1,int param_2)

{
  undefined1 auStack_20 [24];
  
  DAT_00491676 = *(undefined1 *)(param_2 + 0xf);
  protocol_sendcfg_receiver(auStack_20,5,7,0x1f);
  protocol_sendcfg_attr(auStack_20,1,0,0,0);
  protocol_sendcfg_version(auStack_20,1);
  protocol_send(auStack_20,0x1502,&DAT_00491676,1);
  return;
}


