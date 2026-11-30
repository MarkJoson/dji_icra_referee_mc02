/* 00437a70 atcah_mac */

undefined4 atcah_mac(byte *param_1)

{
  byte bVar1;
  int iVar2;
  void *pvVar3;
  undefined1 auStack_78 [32];
  undefined1 auStack_58 [32];
  unsigned char __pad16[16]; unsigned char __frame[112];
#define local_38 (*( undefined1 * )( __frame + 0 ))
#define local_37 (*( byte * )( __frame + 1 ))
#define local_36 (*( undefined1 * )( __frame + 2 ))
#define local_35 (*( undefined1 * )( __frame + 3 ))
#define local_1c (*( int_u * )( __frame + 28 ))
#define local_18 (*( int_u * )( __frame + 32 ))
#define local_14 (*( byte * )( __frame + 36 ))

  undefined1 auStack_34 [20];
  undefined1 *local_20;

  local_1c = *(int_u *)(param_1 + 0xc);
  bVar1 = *param_1;
  local_18 = *(int_u *)(param_1 + 0x10);
  if (*(int_u *)(param_1 + 0x14) != 0) {
    if ((bVar1 & 0x88) != 0) {
      return 0xe2;
    }
    if (((bVar1 & 2) == 0) && (*(int_u *)(param_1 + 8) == 0)) {
      return 0xe2;
    }
    if (((bVar1 & 1) == 0) && (*(int_u *)(param_1 + 4) == 0)) {
      return 0xe2;
    }
    if (((((bVar1 & 3) == 0) || (*(int_u *)(param_1 + 0x18) != 0)) &&
        (((bVar1 & 0x30) == 0 || (local_1c != 0)))) && (((bVar1 & 0x40) == 0 || (local_18 != 0)))) {
      if ((bVar1 & 3) != 0) {
        iVar2 = *(int_u *)(param_1 + 0x18);
        if (((*(uint *)(iVar2 + 0x20) & 0x1800000) != 0x800000) ||
           (((*(uint *)(iVar2 + 0x20) >> 0x1b ^ (uint)(bVar1 >> 2)) & 1) != 0)) {
          *(ushort *)(iVar2 + 0x20) = *(ushort *)(iVar2 + 0x20) & 0xff7f;
          return 0xf4;
        }
      }
      if ((bVar1 & 2) == 0) {
        pvVar3 = *(void **)(param_1 + 8);
      }
      else {
        pvVar3 = *(void **)(param_1 + 0x18);
      }
      local_14 = bVar1;
      memcpy(auStack_78,pvVar3,0x20);
      if ((bVar1 & 1) == 0) {
        pvVar3 = *(void **)(param_1 + 4);
      }
      else {
        pvVar3 = *(void **)(param_1 + 0x18);
      }
      memcpy(auStack_58,pvVar3,0x20);
      local_38 = 8;
      local_36 = (undefined1)*(undefined2 *)(param_1 + 2);
      local_35 = (undefined1)((ushort)*(undefined2 *)(param_1 + 2) >> 8);
      local_20 = auStack_34;
      local_37 = bVar1;
      atcah_include_data(&local_20);
      atcac_sw_sha2_256(auStack_78,0x58,*(undefined4 *)(param_1 + 0x14));
      iVar2 = *(int_u *)(param_1 + 0x18);
      if (iVar2 != 0) {
        *(ushort *)(iVar2 + 0x20) = *(ushort *)(iVar2 + 0x20) & 0xff7f;
      }
      return 0;
    }
  }
  return 0xe2;
}


