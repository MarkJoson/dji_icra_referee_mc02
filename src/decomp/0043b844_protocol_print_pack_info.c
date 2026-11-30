/* 0043b844 protocol_print_pack_info */
/* Renamed: auStack_10 -> ver_buf */

void protocol_print_pack_info(void)

{
  undefined1 ver_buf [12];
  
  protocol_get_ver_datalen(ver_buf);
  return;
}


