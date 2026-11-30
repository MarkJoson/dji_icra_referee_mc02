/* 0043c008 protocol_pack_ack_send */
/* Renamed: param_1 -> pack, auStack_20 -> sendcfg, local_17 -> ack_byte */

undefined4 protocol_pack_ack_send(int pack)

{
  undefined1 sendcfg [9];
  unsigned char __pad16[16]; unsigned char __frame[144];
#define ack_byte (*( undefined1 * )( __frame + 0 )) /* was local_17 */
  protocol_sendcfg_receiver
            (sendcfg,*(undefined1 *)(pack + 8),*(byte *)(pack + 9) >> 5,
             *(byte *)(pack + 9) & 0x1f);
  ack_byte = 0x80;
  protocol_send(sendcfg,*(ushort *)(pack + 0xd) >> 8 | *(ushort *)(pack + 0xd) << 8,
                pack + 10,2);
  return 0;
}


