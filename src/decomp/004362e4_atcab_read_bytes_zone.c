/* 004362e4 atcab_read_bytes_zone */

int atcab_read_bytes_zone(byte param_1,ushort param_2,uint param_3,int param_4,uint param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined1 auStack_58 [32];
  unsigned char __pad16[16]; unsigned char __frame[24];
#define local_38 (*( uint (*)[2] )( __frame + 0 ))
#define local_30 (*( size_t * )( __frame + 8 ))

  local_38[0] = 0;
  if (param_1 < 3) {
    if ((param_1 == 2) && (0xf < param_2)) {
      return 0xe2;
    }
    if (param_5 == 0) {
      return 0;
    }
    if (param_4 != 0) {
      iVar1 = atcab_get_zone_size(param_1,param_2,local_38);
      if (iVar1 != 0) {
        return iVar1;
      }
      if (local_38[0] < param_5 + param_3) {
        return 0xe2;
      }
      uVar5 = param_3 >> 5;
      iVar1 = 0x20;
      uVar6 = 0;
      uVar4 = 0;
      while( true ) {
        if (param_5 <= uVar4) {
          return 0;
        }
        if ((iVar1 == 0x20) && (local_38[0] + uVar5 * -0x20 < 0x20)) {
          uVar6 = uVar4 + param_3 >> 2 & 7;
          iVar1 = 4;
        }
        iVar2 = atcab_read_zone(param_1,param_2,uVar5 & 0xff,uVar6 & 0xff,auStack_58,iVar1);
        if (iVar2 != 0) break;
        iVar2 = uVar6 + uVar5 * 8;
        iVar3 = 0;
        if ((uint)(iVar2 * 4) < param_3) {
          iVar3 = param_3 + iVar2 * -4;
        }
        local_30 = iVar1 - iVar3;
        if (param_5 - uVar4 < (uint)(iVar1 - iVar3)) {
          local_30 = param_5 - uVar4;
        }
        memcpy((void *)(param_4 + uVar4),auStack_58 + iVar3,local_30);
        uVar4 = uVar4 + local_30;
        if (iVar1 == 0x20) {
          uVar5 = uVar5 + 1;
        }
        else {
          uVar6 = uVar6 + 1;
        }
      }
      return iVar2;
    }
  }
  return 0xe2;
}


