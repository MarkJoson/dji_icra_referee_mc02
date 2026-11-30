/* 00438618 atcah_privwrite_auth_mac */

undefined4 atcah_privwrite_auth_mac(undefined1 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined1 auStack_90 [32];
  unsigned char __pad16[16]; unsigned char __frame[108];
#define local_70 (*( undefined1 * )( __frame + 0 ))
#define local_6f (*( undefined1 * )( __frame + 1 ))
#define local_6e (*( undefined1 * )( __frame + 2 ))
#define local_6d (*( undefined1 * )( __frame + 3 ))
#define local_6c (*( undefined1 * )( __frame + 4 ))
#define local_6b (*( undefined1 * )( __frame + 5 ))
#define local_6a (*( undefined1 * )( __frame + 6 ))
#define local_30 (*( byte (*)[36] )( __frame + 64 ))

  undefined1 auStack_69 [21];
  undefined1 auStack_54 [4];
  byte abStack_50 [32];

  if ((*(int_u *)(param_1 + 8) == 0) || (iVar1 = *(int_u *)(param_1 + 0x14), iVar1 == 0)) {
    uVar2 = 0xe2;
  }
  else if ((*(uint *)(iVar1 + 0x20) & 0x1800000) == 0x800000) {
    iVar1 = 0;
    do {
      pbVar6 = (byte *)(*(int_u *)(param_1 + 8) + iVar1);
      pbVar5 = (byte *)(*(int_u *)(param_1 + 0x14) + iVar1);
      pbVar4 = (byte *)(*(int_u *)(param_1 + 0xc) + iVar1);
      iVar1 = iVar1 + 1;
      *pbVar4 = *pbVar6 ^ *pbVar5;
    } while (iVar1 != 0x20);
    atcac_sw_sha2_256(*(undefined4 *)(param_1 + 0x14),0x20,local_30);
    iVar1 = 0x20;
    do {
      pbVar6 = (byte *)(*(int_u *)(param_1 + 8) + iVar1);
      pbVar4 = abStack_50 + iVar1;
      pbVar5 = (byte *)(*(int_u *)(param_1 + 0xc) + iVar1);
      iVar1 = iVar1 + 1;
      *pbVar5 = *pbVar6 ^ *pbVar4;
    } while (iVar1 != 0x24);
    iVar1 = *(int_u *)(param_1 + 0x10);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      memcpy(auStack_90,*(void **)(param_1 + 0x14),0x20);
      local_70 = 0x46;
      local_6f = *param_1;
      local_6e = (undefined1)*(undefined2 *)(param_1 + 2);
      local_6d = (undefined1)((ushort)*(undefined2 *)(param_1 + 2) >> 8);
      puVar3 = *(undefined1 **)(param_1 + 4);
      local_6c = puVar3[8];
      local_6b = *puVar3;
      local_6a = puVar3[1];
      memset(auStack_69,0,0x15);
      memcpy(auStack_54,*(void **)(param_1 + 8),0x24);
      atcac_sw_sha2_256(auStack_90,0x60,iVar1);
      uVar2 = 0;
    }
  }
  else {
    *(ushort *)(iVar1 + 0x20) = *(ushort *)(iVar1 + 0x20) & 0xff7f;
    uVar2 = 0xf4;
  }
  return uVar2;
}


