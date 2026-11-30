/* 0043f6b0 protocol_set_kecek */

undefined4 protocol_set_kecek(void *param_1,int param_2)

{
  undefined4 uVar1;
  unsigned char __pad16[16]; unsigned char __frame[36];
#define local_28 (*( undefined4 * )( __frame + 0 ))
#define local_24 (*( undefined4 * )( __frame + 4 ))
#define local_20 (*( undefined4 * )( __frame + 8 ))
#define local_1c (*( undefined4 * )( __frame + 12 ))
#define local_18 (*( undefined4 * )( __frame + 16 ))
#define local_14 (*( undefined4 * )( __frame + 20 ))

  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  uVar1 = 0x1a;
  if ((DAT_018935c0 != '\x01') && (uVar1 = 0x18, param_2 == 0x10)) {
    memcpy(&DAT_018935c4,param_1,0x10);
    tea_init_ctx_iv(&local_28,&DAT_004743bc,&DAT_004743ac);
    tea_cfb_decrypt(&local_28,&DAT_018935d4,&DAT_018935c4,0x10);
    DAT_018935c0 = '\x01';
    uVar1 = 0;
  }
  return uVar1;
}


