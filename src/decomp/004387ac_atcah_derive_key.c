/* 004387ac atcah_derive_key */

undefined4 atcah_derive_key(byte *param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  void *__src;
  int iVar5;
  undefined1 auStack_78 [32];
  unsigned char __pad16[16]; unsigned char __frame[44];
#define local_58 (*( undefined1 * )( __frame + 0 ))
#define local_57 (*( byte * )( __frame + 1 ))
#define local_56 (*( undefined1 * )( __frame + 2 ))
#define local_55 (*( undefined1 * )( __frame + 3 ))
#define local_54 (*( undefined1 * )( __frame + 4 ))
#define local_53 (*( undefined1 * )( __frame + 5 ))
#define local_52 (*( undefined1 * )( __frame + 6 ))

  undefined1 auStack_51 [25];
  undefined1 auStack_38 [32];
  
  if (*(void **)(param_1 + 8) == (void *)0x0) {
    uVar3 = 0xe2;
  }
  else {
    iVar5 = *(int_u *)(param_1 + 0xc);
    uVar3 = 0xe2;
    if ((((iVar5 != 0) && (__src = *(void **)(param_1 + 0x10), __src != (void *)0x0)) &&
        (bVar1 = *param_1, (bVar1 & 0xfb) == 0)) && (uVar2 = *(ushort *)(param_1 + 2), uVar2 < 0x10)
       ) {
      if (((*(uint *)((int)__src + 0x20) & 0x1800000) == 0x800000) &&
         (((*(uint *)((int)__src + 0x20) >> 0x1b ^ (uint)(bVar1 >> 2)) & 1) == 0)) {
        memcpy(auStack_78,*(void **)(param_1 + 8),0x20);
        local_58 = 0x1c;
        puVar4 = *(undefined1 **)(param_1 + 4);
        local_56 = (undefined1)uVar2;
        local_55 = 0;
        local_54 = puVar4[8];
        local_53 = *puVar4;
        local_52 = puVar4[1];
        local_57 = bVar1;
        memset(auStack_51,0,0x19);
        memcpy(auStack_38,__src,0x20);
        atcac_sw_sha2_256(auStack_78,0x60,iVar5);
        *(ushort *)(*(int_u *)(param_1 + 0x10) + 0x20) =
             *(ushort *)(*(int_u *)(param_1 + 0x10) + 0x20) & 0xff7f;
        uVar3 = 0;
      }
      else {
        *(ushort *)((int)__src + 0x20) = *(ushort *)((int)__src + 0x20) & 0xff7f;
        uVar3 = 0xf4;
      }
    }
  }
  return uVar3;
}


