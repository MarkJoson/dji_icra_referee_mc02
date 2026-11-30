/* 004378fc atcah_nonce */

undefined4 atcah_nonce(byte *param_1)

{
  byte bVar1;
  int iVar2;
  ushort uVar3;
  void *__src;
  void *__dest;
  undefined1 auStack_50 [32];
  undefined1 auStack_30 [20];
  unsigned char __pad16[16]; unsigned char __frame[38];
#define local_1c (*( undefined1 * )( __frame + 0 ))
#define local_1b (*( byte * )( __frame + 1 ))
#define local_1a (*( undefined1 * )( __frame + 2 ))

  __dest = *(void **)(param_1 + 0xc);
  if ((__dest == (void *)0x0) || (__src = *(void **)(param_1 + 4), __src == (void *)0x0)) {
    return 0xe2;
  }
  bVar1 = *param_1;
  if (3 < bVar1) {
    return 0xe2;
  }
  if (bVar1 == 2) {
    return 0xe2;
  }
  if (bVar1 < 2) {
    if (*(void **)(param_1 + 8) == (void *)0x0) {
      return 0xe2;
    }
    memcpy(auStack_50,*(void **)(param_1 + 8),0x20);
    memcpy(auStack_30,__src,0x14);
    local_1c = 0x16;
    local_1a = 0;
    local_1b = bVar1;
    atcac_sw_sha2_256(auStack_50,0x37,__dest);
    iVar2 = *(int_u *)(param_1 + 0xc);
    uVar3 = *(ushort *)(iVar2 + 0x20) & 0xf7ff;
  }
  else {
    if (bVar1 != 3) goto LAB_004379e8;
    memcpy(__dest,__src,0x20);
    iVar2 = *(int_u *)(param_1 + 0xc);
    uVar3 = *(ushort *)(iVar2 + 0x20) | 0x800;
  }
  *(ushort *)(iVar2 + 0x20) = uVar3;
LAB_004379e8:
  *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) = *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) & 0xfff;
  *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) = *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) & 0xfbff
  ;
  *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) = *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) & 0xfeff
  ;
  *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) = *(ushort *)(*(int_u *)(param_1 + 0xc) + 0x20) | 0x80;
  return 0;
}


