/* 0043a464 sw_sha256_init */
/* Renamed: param_1 -> ctx */
#define k_sha256_iv_0 0x6a09e667
#define k_sha256_iv_1 0xbb67ae85
#define k_sha256_iv_2 0x3c6ef372
#define k_sha256_iv_3 0xa54ff53a
#define k_sha256_iv_4 0x510e527f
#define k_sha256_iv_5 0x9b05688c
#define k_sha256_iv_6 0x1f83d9ab
#define k_sha256_iv_7 0x5be0cd19

void sw_sha256_init(void *ctx)

{
  memset(ctx,0,0xa8);
  *(undefined4 *)((int)ctx + 0x88) = k_sha256_iv_0;
  *(undefined4 *)((int)ctx + 0x8c) = k_sha256_iv_1;
  *(undefined4 *)((int)ctx + 0x90) = k_sha256_iv_2;
  *(undefined4 *)((int)ctx + 0x94) = k_sha256_iv_3;
  *(undefined4 *)((int)ctx + 0x98) = k_sha256_iv_4;
  *(undefined4 *)((int)ctx + 0x9c) = k_sha256_iv_5;
  *(undefined4 *)((int)ctx + 0xa0) = k_sha256_iv_6;
  *(undefined4 *)((int)ctx + 0xa4) = k_sha256_iv_7;
  return;
}


