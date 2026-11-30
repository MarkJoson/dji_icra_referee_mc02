/* 00438a98 atcah_gen_key_msg */

undefined4 atcah_gen_key_msg(byte *param_1)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  void *__src;
  size_t __n;
  void *__src_00;
  undefined1 auStack_a0 [32];
  unsigned char __pad16[16]; unsigned char __frame[80];
#define local_80 (*( undefined1 * )( __frame + 0 ))
#define local_7f (*( undefined1 * )( __frame + 1 ))
#define local_7e (*( undefined1 * )( __frame + 2 ))
#define local_7d (*( undefined1 * )( __frame + 3 ))
#define local_7c (*( undefined1 * )( __frame + 4 ))
#define local_7b (*( undefined1 * )( __frame + 5 ))
#define local_7a (*( undefined1 * )( __frame + 6 ))

  undefined1 auStack_20 [4];
  
  if (param_1 != (byte *)0x0) {
    __src_00 = *(void **)(param_1 + 4);
    if (__src_00 == (void *)0x0) {
      return 0xe2;
    }
    puVar2 = *(undefined1 **)(param_1 + 0x10);
    if (puVar2 == (undefined1 *)0x0) {
      return 0xe2;
    }
    __src = *(void **)(param_1 + 0x14);
    if (__src == (void *)0x0) {
      return 0xe2;
    }
    __n = *(size_t *)(param_1 + 8);
    if (0x57 < __n - 1) {
      return 0xe2;
    }
    memset(auStack_a0,0,0x80);
    memcpy(auStack_a0,__src,0x20);
    local_80 = 0x40;
    if ((*param_1 & 0x10) == 0) {
      return 0;
    }
    puVar1 = *(undefined1 **)(param_1 + 0xc);
    if (puVar1 != (undefined1 *)0x0) {
      local_7f = *puVar1;
      local_7e = puVar1[1];
      local_7d = puVar1[2];
      local_7c = puVar2[8];
      local_7b = *puVar2;
      local_7a = puVar2[1];
      memcpy(auStack_20 + -__n,__src_00,__n);
      atcac_sw_sha2_256(auStack_a0,0x80,__src);
      *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) & 0xfbff;
      *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) | 0x200;
      *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) & 0xfff | (ushort)param_1[3] << 0xc;
      return 0;
    }
  }
  return 0xe2;
}


