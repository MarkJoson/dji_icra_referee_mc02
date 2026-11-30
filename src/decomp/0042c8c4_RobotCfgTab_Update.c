/* 0042c8c4 RobotCfgTab_Update */

undefined4 RobotCfgTab_Update(void *param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  ushort *puVar8;
  unsigned char __pad16[16]; unsigned char __frame[65296];
#define local_170 (*( uint * )( __frame + 0 ))
#define local_16c (*( char (*)[8] )( __frame + 4 ))
#define local_164 (*( ushort * )( __frame + 12 ))
#define local_162 (*( ushort * )( __frame + 14 ))
#define local_160 (*( ushort * )( __frame + 16 ))
#define local_15e (*( ushort * )( __frame + 18 ))
#define local_15c (*( ushort * )( __frame + 20 ))
#define local_15a (*( ushort * )( __frame + 22 ))
#define local_158 (*( ushort * )( __frame + 24 ))
#define local_156 (*( ushort * )( __frame + 26 ))
#define local_154 (*( ushort * )( __frame + 28 ))
#define local_142 (*( ushort (*)[25] )( __frame + 46 ))
#define local_110 (*( undefined1 (*)[57] )( __frame + 96 ))
#define local_d7 (*( undefined1 (*)[3] )( __frame + 153 ))

  ushort auStack_d4 [90];
  
  if (param_1 != (void *)0x0) {
    memcpy(&local_170,param_1,0x147);
    if (((local_170 << 0x18 | local_170 >> 0x18 | local_170 >> 8 & 0xff00 |
         (local_170 & 0xff00) << 8) == 0x783a084f) && (local_16c[0] == '\x02')) {
      local_164 = local_164 >> 8 | local_164 << 8;
      local_162 = local_162 >> 8 | local_162 << 8;
      local_160 = local_160 >> 8 | local_160 << 8;
      local_15e = local_15e >> 8 | local_15e << 8;
      local_15c = local_15c >> 8 | local_15c << 8;
      local_15a = local_15a >> 8 | local_15a << 8;
      local_158 = local_158 >> 8 | local_158 << 8;
      local_156 = local_156 >> 8 | local_156 << 8;
      local_154 = local_154 >> 8 | local_154 << 8;
      iVar6 = 0;
      puVar8 = local_142;
      do {
        uVar5 = HOST_ENDIAN_FLOAT(*(undefined4 *)(local_142 + iVar6 * 9 + -2));
        iVar7 = iVar6 * 0x13;
        *(undefined4 *)(local_142 + iVar6 * 9 + -2) = uVar5;
        *puVar8 = *puVar8 >> 8 | *puVar8 << 8;
        uVar1 = local_110[iVar7 + 1];
        local_110[iVar7 + 1] = local_110[iVar7];
        uVar2 = local_110[iVar7 + 2];
        local_110[iVar7] = uVar1;
        local_110[iVar7 + 2] = local_110[iVar7 + 3];
        local_110[iVar7 + 3] = uVar2;
        uVar1 = local_110[iVar7 + 0x12];
        local_110[iVar7 + 0x12] = local_110[iVar7 + 0x11];
        local_110[iVar7 + 0x11] = uVar1;
        iVar7 = iVar6 + 1;
        uVar5 = HOST_ENDIAN_FLOAT(*(undefined4 *)(local_d7 + iVar6 * 0x12));
        *(undefined4 *)(local_d7 + iVar6 * 0x12) = uVar5;
        uVar3 = auStack_d4[iVar6 * 9];
        uVar4 = auStack_d4[iVar6 * 9 + 1];
        auStack_d4[iVar6 * 9] = uVar3 & 0xff00 | uVar4 >> 8;
        auStack_d4[iVar6 * 9 + 1] = uVar4 & 0xff | uVar3 << 8;
        iVar6 = iVar7;
        puVar8 = puVar8 + 9;
      } while (iVar7 != 3);
      memcpy(workCfgTab,local_16c,0x145);
      FUN_0042c4dc();
      memcpy(param_1,&local_170,0x149);
      return 0;
    }
    DAT_00491d38 = 0;
  }
  return 0xffffffff;
}


