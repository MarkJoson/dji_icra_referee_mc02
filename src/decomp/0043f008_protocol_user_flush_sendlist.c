/* 0043f008 protocol_user_flush_sendlist */
/* Rewritten: byte-walk over eight 0x68 send objects; Ghidra scaled the
   index again through a pointer expression. */

undefined4 protocol_user_flush_sendlist(void)

{
  uint off;

  off = 0;
  do {
    protocol_flush_list((undefined4 *)((uchar_u *)&g_protocol_user_port_tab + off));
    off = off + 0x68;
  } while (off != 0x340);
  return 0;
}
