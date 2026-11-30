/* 00440bc8 AES_ctx_set_iv */

void AES_ctx_set_iv(int param_1,void *param_2)

{
  memcpy((void *)(param_1 + 0xb0),param_2,0x10);
  return;
}


