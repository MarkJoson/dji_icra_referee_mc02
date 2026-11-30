/* 004369e4 atcab_hw_sha2_256_init */

void atcab_hw_sha2_256_init(void *param_1)

{
  memset(param_1,0,0xa8);
  atcab_sha_start();
  return;
}


