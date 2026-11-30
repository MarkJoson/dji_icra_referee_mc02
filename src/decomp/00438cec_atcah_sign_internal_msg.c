/* 00438cec atcah_sign_internal_msg */

undefined4 atcah_sign_internal_msg(byte *param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  void *__src;
  undefined1 auStack_48 [32];
  unsigned char __pad16[16]; unsigned char __frame[81];
#define local_28 (*( undefined1 * )( __frame + 0 ))
#define local_27 (*( byte * )( __frame + 1 ))
#define local_26 (*( undefined1 * )( __frame + 2 ))
#define local_25 (*( undefined1 * )( __frame + 3 ))
#define local_24 (*( undefined1 * )( __frame + 4 ))
#define local_23 (*( undefined1 * )( __frame + 5 ))
#define local_22 (*( undefined1 * )( __frame + 6 ))
#define local_21 (*( undefined1 * )( __frame + 7 ))
#define local_20 (*( byte * )( __frame + 8 ))
#define local_1d (*( undefined1 * )( __frame + 11 ))
#define local_18 (*( undefined1 * )( __frame + 16 ))
#define local_17 (*( undefined1 * )( __frame + 17 ))
#define local_16 (*( undefined1 * )( __frame + 18 ))
#define local_15 (*( undefined1 * )( __frame + 19 ))
#define local_14 (*( byte * )( __frame + 20 ))
#define local_13 (*( byte * )( __frame + 21 ))

  undefined1 auStack_1c [4];

  if ((param_1 == (byte *)0x0) || (__src = *(void **)(param_1 + 0x10), __src == (void *)0x0)) {
    uVar1 = 0xe2;
  }
  else {
    puVar2 = *(undefined1 **)(param_1 + 0xc);
    uVar1 = 0xe2;
    if (puVar2 != (undefined1 *)0x0) {
      memset(auStack_48,0,0x37);
      memcpy(auStack_48,__src,0x20);
      local_26 = (undefined1)*(undefined2 *)(param_1 + 2);
      local_25 = (undefined1)((ushort)*(undefined2 *)(param_1 + 2) >> 8);
      local_28 = 0x41;
      local_24 = (undefined1)*(undefined2 *)(param_1 + 4);
      local_23 = (undefined1)((ushort)*(undefined2 *)(param_1 + 4) >> 8);
      local_27 = *param_1;
      local_22 = (undefined1)*(undefined2 *)(param_1 + 6);
      local_21 = (undefined1)((ushort)*(undefined2 *)(param_1 + 6) >> 8);
      local_20 = (byte)(*(uint *)((int)__src + 0x20) >> 0x17) & 0x10 |
                 (byte)((uint)*(undefined4 *)((int)__src + 0x20) >> 0x1c) |
                 (byte)(*(uint *)((int)__src + 0x20) >> 0x15) & 0x20 |
                 (byte)(*(uint *)((int)__src + 0x20) >> 0x13) & 0x40 |
                 *(char *)((int)__src + 0x20) << 7;
      local_1d = puVar2[8];
      local_18 = *puVar2;
      local_17 = puVar2[1];
      if ((local_27 & 0x40) != 0) {
        memcpy(auStack_1c,puVar2 + 4,4);
        local_16 = puVar2[2];
        local_15 = puVar2[3];
      }
      local_14 = param_1[10] ^ 1;
      local_13 = param_1[0xb];
      if (*(void **)(param_1 + 0x14) != (void *)0x0) {
        memcpy(*(void **)(param_1 + 0x14),auStack_48,0x37);
      }
      if (*(void **)(param_1 + 0x18) != (void *)0x0) {
        memcpy(*(void **)(param_1 + 0x18),&local_27,10);
        memcpy((void *)(*(int_u *)(param_1 + 0x18) + 10),auStack_1c,4);
        memcpy((void *)(*(int_u *)(param_1 + 0x18) + 0xe),&local_16,5);
      }
      if (*(int_u *)(param_1 + 0x1c) == 0) {
        uVar1 = 0;
      }
      else {
        uVar1 = atcac_sw_sha2_256(auStack_48,0x37);
      }
    }
  }
  return uVar1;
}


