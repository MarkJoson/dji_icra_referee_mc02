/* 004384cc atcah_write_auth_mac */

undefined4 atcah_write_auth_mac(undefined1 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined1 auStack_70 [32];
  unsigned char __pad16[16]; unsigned char __frame[34];
#define local_50 (*( undefined1 * )( __frame + 0 ))
#define local_4f (*( undefined1 * )( __frame + 1 ))
#define local_4e (*( undefined1 * )( __frame + 2 ))
#define local_4d (*( undefined1 * )( __frame + 3 ))
#define local_4c (*( undefined1 * )( __frame + 4 ))
#define local_4b (*( undefined1 * )( __frame + 5 ))
#define local_4a (*( undefined1 * )( __frame + 6 ))

  undefined1 auStack_49 [25];
  undefined1 auStack_30 [36];
  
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
    iVar1 = *(int_u *)(param_1 + 0x10);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      memcpy(auStack_70,*(void **)(param_1 + 0x14),0x20);
      local_50 = 0x12;
      local_4f = *param_1;
      local_4e = (undefined1)*(undefined2 *)(param_1 + 2);
      local_4d = (undefined1)((ushort)*(undefined2 *)(param_1 + 2) >> 8);
      puVar3 = *(undefined1 **)(param_1 + 4);
      local_4c = puVar3[8];
      local_4b = *puVar3;
      local_4a = puVar3[1];
      memset(auStack_49,0,0x19);
      memcpy(auStack_30,*(void **)(param_1 + 8),0x20);
      atcac_sw_sha2_256(auStack_70,0x60,iVar1);
      uVar2 = 0;
    }
  }
  else {
    *(ushort *)(iVar1 + 0x20) = *(ushort *)(iVar1 + 0x20) & 0xff7f;
    uVar2 = 0xf4;
  }
  return uVar2;
}


