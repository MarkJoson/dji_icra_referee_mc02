/* 0043c008 protocol_pack_ack_send */

undefined4 protocol_pack_ack_send(int param_1)

{
  undefined1 auStack_20 [9];
  undefined1 local_17;
  
  protocol_sendcfg_receiver
            (auStack_20,*(undefined1 *)(param_1 + 8),*(byte *)(param_1 + 9) >> 5,
             *(byte *)(param_1 + 9) & 0x1f);
  local_17 = 0x80;
  protocol_send(auStack_20,*(ushort *)(param_1 + 0xd) >> 8 | *(ushort *)(param_1 + 0xd) << 8,
                param_1 + 10,2);
  return 0;
}


