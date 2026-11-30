/* 00437c40 atcah_check_mac */

undefined4 atcah_check_mac(byte *param_1)

{
  byte bVar1;
  void *pvVar2;
  void *__src;
  undefined1 *puVar3;
  int iVar4;
  undefined1 auStack_80 [32];
  undefined1 auStack_60 [32];
  undefined1 auStack_40 [4];
  undefined1 auStack_3c [8];
  unsigned char __pad16[16]; unsigned char __frame[39];
#define local_34 (*( undefined1 * )( __frame + 0 ))
#define local_33 (*( undefined1 * )( __frame + 1 ))
#define local_32 (*( undefined1 * )( __frame + 2 ))
#define local_31 (*( undefined1 * )( __frame + 3 ))
#define local_2c (*( undefined1 * )( __frame + 8 ))
#define local_2b (*( undefined1 * )( __frame + 9 ))
#define local_2a (*( undefined1 * )( __frame + 10 ))
#define local_29 (*( undefined1 * )( __frame + 11 ))

  undefined1 auStack_30 [4];

  if ((((param_1 != (byte *)0x0) && (__src = *(void **)(param_1 + 0x10), __src != (void *)0x0)) &&
      (puVar3 = *(undefined1 **)(param_1 + 4), puVar3 != (undefined1 *)0x0)) &&
     (iVar4 = *(int_u *)(param_1 + 0xc), iVar4 != 0)) {
    bVar1 = *param_1;
    if ((((bVar1 & 3) == 0) && (((bVar1 & 0xfb) != 1 || (*(int_u *)(param_1 + 0x1c) == 0)))) ||
       (*(int_u *)(param_1 + 0x20) != 0)) {
      if (((bVar1 & 2) == 0) && (*(int_u *)(param_1 + 0x18) == 0)) {
        return 0xe2;
      }
      if (((bVar1 & 1) == 0) && (*(int_u *)(param_1 + 8) == 0)) {
        return 0xe2;
      }
      if (((bVar1 & 0x20) != 0) && (*(int_u *)(param_1 + 0x14) == 0)) {
        return 0xe2;
      }
      if ((bVar1 & 3) != 0) {
        if ((*(uint *)(*(int_u *)(param_1 + 0x20) + 0x20) & 0x800000) == 0) {
          return 0xf4;
        }
        if ((bVar1 >> 2 & 1) != (*(uint *)(*(int_u *)(param_1 + 0x20) + 0x20) >> 0x1b & 1)) {
          return 0xf4;
        }
      }
      memset(auStack_80,0,0x58);
      if ((bVar1 & 2) == 0) {
        pvVar2 = *(void **)(param_1 + 0x18);
      }
      else {
        pvVar2 = *(void **)(param_1 + 0x20);
      }
      memcpy(auStack_80,pvVar2,0x20);
      if ((bVar1 & 1) == 0) {
        pvVar2 = *(void **)(param_1 + 8);
      }
      else {
        pvVar2 = *(void **)(param_1 + 0x20);
      }
      memcpy(auStack_60,pvVar2,0x20);
      memcpy(auStack_40,__src,4);
      if ((bVar1 & 0x20) != 0) {
        memcpy(auStack_3c,*(void **)(param_1 + 0x14),8);
      }
      local_34 = *(undefined1 *)((int)__src + 4);
      local_33 = *(undefined1 *)((int)__src + 5);
      local_32 = *(undefined1 *)((int)__src + 6);
      local_31 = puVar3[8];
      memcpy(auStack_30,(void *)((int)__src + 7),4);
      local_2c = *puVar3;
      local_2b = puVar3[1];
      local_2a = *(undefined1 *)((int)__src + 0xb);
      local_29 = *(undefined1 *)((int)__src + 0xc);
      atcac_sw_sha2_256(auStack_80,0x58,iVar4);
      if ((*param_1 & 0xfb) != 1) {
        return 0;
      }
      if (*(void **)(param_1 + 0x1c) == (void *)0x0) {
        return 0;
      }
      memcpy(*(void **)(param_1 + 0x20),*(void **)(param_1 + 0x1c),0x20);
      *(ushort *)(*(int_u *)(param_1 + 0x20) + 0x20) =
           *(ushort *)(*(int_u *)(param_1 + 0x20) + 0x20) & 0xfbff;
      *(ushort *)(*(int_u *)(param_1 + 0x20) + 0x20) =
           *(ushort *)(*(int_u *)(param_1 + 0x20) + 0x20) | 0x800;
      *(ushort *)(*(int_u *)(param_1 + 0x20) + 0x20) =
           *(ushort *)(*(int_u *)(param_1 + 0x20) + 0x20) | 0x80;
      return 0;
    }
  }
  return 0xe2;
}


