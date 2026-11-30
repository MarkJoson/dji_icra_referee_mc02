/* 0043f4e0 protocol_encrypt */

undefined4 protocol_encrypt(void *param_1,void *param_2,size_t param_3,uint param_4)

{
  undefined4 uVar1;
  undefined1 auStack_d0 [192];
  
  if (DAT_018935c0 == '\0') {
    memcpy(param_1,param_2,param_3);
    uVar1 = 0x19;
  }
  else if ((param_4 & 7) == 2) {
    tea_init_ctx_iv(auStack_d0,&DAT_018935d4,&DAT_004743ac);
    tea_cfb_encrypt(auStack_d0,param_1,param_2,param_3);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xd;
    if ((param_4 & 7) == 1) {
      AES_init_ctx_iv(auStack_d0,&DAT_018935d4,&DAT_004743ac);
      AES_CTR_xcrypt_buffer(auStack_d0,param_1,param_2,param_3);
      uVar1 = 0;
    }
  }
  return uVar1;
}


