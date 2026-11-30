/* 00440480 tea_encrypt_block (was FUN_00440480) */

#define k_tea_delta (-0x61c88647) /* TEA round delta (0x9e3779b9 as int) */
#define k_tea_final_sum (-0x1c886470) /* 16 * delta: loop stop value */
void tea_encrypt_block(uint *block,int_u *key) __asm__("FUN_00440480");
void tea_encrypt_block(uint *block,int_u *key)

{
  uint v1;
  uint v0;
  int sum;
  
  v0 = *block;
  v1 = block[1];
  /* TEA 16-cycle encrypt: v0/v1 are the two 32-bit block words. */
  sum = 0;
  do {
    sum = sum + k_tea_delta;
    v0 = v0 + (v1 * 0x10 + *key ^ (v1 >> 5) + key[1] ^ v1 + sum);
    v1 = v1 + (v0 * 0x10 + key[2] ^ (v0 >> 5) + key[3] ^ v0 + sum);
  } while (sum != k_tea_final_sum);
  *block = v0;
  block[1] = v1;
  return;
}


