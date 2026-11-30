/* 0043f688 protocol_get_kecek */
/* Renamed: param_1 -> kecek_out */

undefined4 protocol_get_kecek(void *kecek_out)

{
  memcpy(kecek_out,&g_protocol_kecek,0x10);
  return 0x10;
}


