/* 0043f768 protocol_encrypt_init */

undefined4 protocol_encrypt_init(void)

{
  g_protocol_encrypt_enabled = 1;
  memcpy(&g_protocol_encrypt_key,&k_aes_test_key,0x10);
  return 0;
}


