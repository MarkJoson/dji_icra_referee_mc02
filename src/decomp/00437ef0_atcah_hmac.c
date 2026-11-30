/* 00437ef0 atcah_hmac */

undefined4 atcah_hmac(byte *param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  byte *pbVar5;
  unsigned char __pad16[16]; unsigned char __frame[344];
#define local_b0 (*( byte (*)[32] )( __frame + 0 ))
#define local_30 (*( undefined1 * )( __frame + 128 ))
#define local_2f (*( byte * )( __frame + 129 ))
#define local_2e (*( undefined1 * )( __frame + 130 ))
#define local_2d (*( undefined1 * )( __frame + 131 ))
#define local_14 (*( undefined4 * )( __frame + 156 ))
#define local_10 (*( undefined4 * )( __frame + 160 ))
#define local_c (*( byte * )( __frame + 164 ))
  undefined1 auStack_90 [32];
  undefined1 auStack_70 [32];
  undefined1 auStack_50 [32];

  undefined1 auStack_2c [20];
  undefined1 *local_18;

  if (((*(int_u *)(param_1 + 0x10) != 0) && (iVar4 = *(int_u *)(param_1 + 4), iVar4 != 0)) &&
     (iVar2 = *(int_u *)(param_1 + 0x14), iVar2 != 0)) {
    bVar1 = *param_1;
    if ((bVar1 & 0x8b) != 0) {
      return 0xe2;
    }
    if (((bVar1 & 0x30) != 0) && (*(int_u *)(param_1 + 8) == 0)) {
      return 0xe2;
    }
    if (*(int_u *)(param_1 + 0xc) != 0) {
      if (((*(uint *)(iVar2 + 0x20) & 0x1800000) != 0x800000) ||
         (((*(uint *)(iVar2 + 0x20) >> 0x1b ^ (uint)(bVar1 >> 2)) & 1) != 0)) {
        *(ushort *)(iVar2 + 0x20) = *(ushort *)(iVar2 + 0x20) & 0xff7f;
        return 0xf4;
      }
      iVar2 = 0;
      do {
        pbVar3 = local_b0 + iVar2;
        pbVar5 = (byte *)(iVar4 + iVar2);
        iVar2 = iVar2 + 1;
        *pbVar3 = *pbVar5 ^ 0x36;
      } while (iVar2 != 0x20);
      memset(auStack_90,0x36,0x20);
      memset(auStack_70,0,0x20);
      memcpy(auStack_50,*(void **)(param_1 + 0x14),0x20);
      local_2e = (undefined1)*(undefined2 *)(param_1 + 2);
      local_2d = (undefined1)((ushort)*(undefined2 *)(param_1 + 2) >> 8);
      local_14 = *(undefined4 *)(param_1 + 8);
      local_30 = 0x11;
      local_2f = *param_1;
      local_10 = *(undefined4 *)(param_1 + 0xc);
      local_18 = auStack_2c;
      local_c = local_2f;
      atcah_include_data(&local_18);
      atcac_sw_sha2_256(local_b0,0x98,*(undefined4 *)(param_1 + 0x10));
      iVar4 = 0;
      do {
        pbVar3 = local_b0 + iVar4;
        pbVar5 = (byte *)(*(int_u *)(param_1 + 4) + iVar4);
        iVar4 = iVar4 + 1;
        *pbVar3 = *pbVar5 ^ 0x5c;
      } while (iVar4 != 0x20);
      memset(auStack_90,0x5c,0x20);
      memcpy(auStack_70,*(void **)(param_1 + 0x10),0x20);
      atcac_sw_sha2_256(local_b0,0x60,*(undefined4 *)(param_1 + 0x10));
      *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) & 0xff7f;
      return 0;
    }
  }
  return 0xe2;
}


