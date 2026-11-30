/* 0043f6b0 protocol_set_kecek */
/* Renamed: param_1 -> kecek, param_2 -> kecek_len, uVar1 -> rc, local_28 -> tea_ctx_w0, local_24 -> tea_ctx_w1, local_20 -> tea_ctx_w2, local_1c -> tea_ctx_w3, local_18 -> tea_ctx_w4 ... */

undefined4 protocol_set_kecek(void *kecek,int kecek_len)

{
  undefined4 rc;
  unsigned char __pad16[16]; unsigned char __frame[36];
#define tea_ctx_w0 (*( undefined4 * )( __frame + 0 )) /* was local_28 */
#define tea_ctx_w1 (*( undefined4 * )( __frame + 4 )) /* was local_24 */
#define tea_ctx_w2 (*( undefined4 * )( __frame + 8 )) /* was local_20 */
#define tea_ctx_w3 (*( undefined4 * )( __frame + 12 )) /* was local_1c */
#define tea_ctx_w4 (*( undefined4 * )( __frame + 16 )) /* was local_18 */
#define tea_ctx_w5 (*( undefined4 * )( __frame + 20 )) /* was local_14 */

  tea_ctx_w0 = 0;
  tea_ctx_w1 = 0;
  tea_ctx_w2 = 0;
  tea_ctx_w3 = 0;
  tea_ctx_w4 = 0;
  tea_ctx_w5 = 0;
  rc = 0x1a;
  if ((g_protocol_encrypt_enabled != '\x01') && (rc = 0x18, kecek_len == 0x10)) {
    memcpy(&g_protocol_kecek,kecek,0x10);
    tea_init_ctx_iv(&tea_ctx_w0,&k_aes_test_key,&k_protocol_test_iv);
    tea_cfb_decrypt(&tea_ctx_w0,&g_protocol_encrypt_key,&g_protocol_kecek,0x10);
    g_protocol_encrypt_enabled = '\x01';
    rc = 0;
  }
  return rc;
}


