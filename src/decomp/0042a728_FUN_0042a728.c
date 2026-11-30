/* 0042a728 FUN_0042a728 */

void FUN_0042a728(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  memset(&DAT_004918dc,0,0x21c);
  uVar1 = *(uint *)(param_2 + 0x13);
  DAT_00489d3c = uVar1 << 0x18 | uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8;
  uVar1 = *(uint *)(param_2 + 0xf);
  DAT_00491b50 = uVar1 << 0x18 | uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8;
  DAT_00491b4c = (uint)(*(ushort *)(param_2 + 0x17) >> 8) |
                 ((int)(short)*(ushort *)(param_2 + 0x17) & 0xffU) << 8;
  DAT_00491b0c = DAT_00491b4c;
  DAT_00491b04 = DAT_00489d3c;
  DAT_00491b08 = DAT_00491b50;
  if (0x200 < DAT_00491b4c) {
    DAT_00491b4c = 0x200;
  }
  DAT_00491b54 = 0;
  DAT_00489d30 = 0xffffffff;
  return;
}


