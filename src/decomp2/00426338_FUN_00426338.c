/* 00426338 FUN_00426338 */

void FUN_00426338(undefined4 param_1,int param_2)

{
  undefined1 auStack_20 [24];
  
  if (*(char *)(param_2 + 8) != -0x80) {
    protocol_sendcfg_receiver(auStack_20,0x80,0,0);
    protocol_sendcfg_version(auStack_20,1);
    protocol_sendcfg_attr(auStack_20,1,0,0,0);
    protocol_send(auStack_20,0x2f,param_2 + 0xf,
                  (uint)*(byte *)(param_2 + 2) | (*(byte *)(param_2 + 1) & 0xf) << 8);
  }
  return;
}


