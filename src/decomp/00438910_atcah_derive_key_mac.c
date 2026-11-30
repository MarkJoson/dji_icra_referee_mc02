/* 00438910 atcah_derive_key_mac */

undefined4 atcah_derive_key_mac(byte *param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined1 auStack_40 [32];
  unsigned char __pad16[16]; unsigned char __frame[44];
#define local_20 (*( undefined1 * )( __frame + 0 ))
#define local_1f (*( byte * )( __frame + 1 ))
#define local_1e (*( undefined1 * )( __frame + 2 ))
#define local_1d (*( undefined1 * )( __frame + 3 ))
#define local_1c (*( undefined1 * )( __frame + 4 ))
#define local_1b (*( undefined1 * )( __frame + 5 ))
#define local_1a (*( undefined1 * )( __frame + 6 ))

  if ((*(void **)(param_1 + 8) == (void *)0x0) || (iVar5 = *(int_u *)(param_1 + 0xc), iVar5 == 0)) {
    uVar3 = 0xe2;
  }
  else {
    bVar1 = *param_1;
    uVar3 = 0xe2;
    if ((bVar1 & 0xfb) == 0) {
      uVar2 = *(ushort *)(param_1 + 2);
      if (uVar2 < 0x10) {
        memcpy(auStack_40,*(void **)(param_1 + 8),0x20);
        local_20 = 0x1c;
        puVar4 = *(undefined1 **)(param_1 + 4);
        local_1e = (undefined1)uVar2;
        local_1d = 0;
        local_1c = puVar4[8];
        local_1b = *puVar4;
        local_1a = puVar4[1];
        local_1f = bVar1;
        atcac_sw_sha2_256(auStack_40,0x27,iVar5);
        uVar3 = 0;
      }
    }
  }
  return uVar3;
}


