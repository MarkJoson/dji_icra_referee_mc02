/* 0043612c atcab_write_bytes_zone */

int atcab_write_bytes_zone(byte param_1,ushort param_2,uint param_3,int param_4,uint param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_30 (*( uint (*)[2] )( __frame + 0 ))
  local_30[0] = 0;
  if (param_1 < 3) {
    if ((((param_1 != 2) || (iVar1 = 0xe2, param_2 < 0x10)) && (iVar1 = 0, param_5 != 0)) &&
       ((iVar1 = 0xe2, param_4 != 0 && (iVar1 = 0xe2, ((param_5 | param_3) & 3) == 0)))) {
      iVar1 = atcab_get_zone_size(param_1,param_2,local_30);
      if ((iVar1 == 0) && (iVar1 = 0xe2, param_5 + param_3 <= local_30[0])) {
        uVar3 = param_3 >> 5;
        uVar4 = (param_3 & 0x1f) >> 2;
        uVar2 = 0;
LAB_004361f8:
        iVar1 = 0;
        if (uVar2 < param_5) {
          if ((uVar4 == 0) && (0x1f < param_5 - uVar2)) {
            if ((param_1 != 0) || (uVar3 != 2)) {
              iVar1 = atcab_write_zone(param_1,param_2,uVar3 & 0xff,0,param_4 + uVar2,0x20);
              uVar2 = uVar2 + 0x20;
              if (iVar1 != 0) {
                return iVar1;
              }
              uVar3 = uVar3 + 1;
              goto LAB_004361f8;
            }
LAB_0043628c:
            iVar1 = atcab_write_zone(param_1,param_2,uVar3 & 0xff,uVar4,param_4 + uVar2,4);
            if (iVar1 != 0) {
              return iVar1;
            }
          }
          else if ((param_1 != 0) || ((uVar3 != 2 || (uVar4 != 5)))) goto LAB_0043628c;
          uVar4 = uVar4 + 1;
          uVar2 = uVar2 + 4;
          if (uVar4 == 8) {
            uVar3 = uVar3 + 1;
            uVar4 = 0;
          }
          goto LAB_004361f8;
        }
      }
    }
  }
  else {
    iVar1 = 0xe2;
  }
  return iVar1;
}


