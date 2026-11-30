/* 0043a464 sw_sha256_init */

void sw_sha256_init(void *param_1)

{
  memset(param_1,0,0xa8);
  *(undefined4 *)((int)param_1 + 0x88) = 0x6a09e667;
  *(undefined4 *)((int)param_1 + 0x8c) = 0xbb67ae85;
  *(undefined4 *)((int)param_1 + 0x90) = 0x3c6ef372;
  *(undefined4 *)((int)param_1 + 0x94) = 0xa54ff53a;
  *(undefined4 *)((int)param_1 + 0x98) = 0x510e527f;
  *(undefined4 *)((int)param_1 + 0x9c) = 0x9b05688c;
  *(undefined4 *)((int)param_1 + 0xa0) = 0x1f83d9ab;
  *(undefined4 *)((int)param_1 + 0xa4) = 0x5be0cd19;
  return;
}


