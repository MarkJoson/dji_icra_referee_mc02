/* 0043a85c get_crc16 */

uint get_crc16(byte *param_1,int param_2,uint param_3)

{
  byte *pbVar1;
  
  param_3 = param_3 & 0xffff;
  if (param_1 == (byte *)0x0) {
    return 0xffff;
  }
  pbVar1 = param_1;
  while (pbVar1 != param_1 + param_2) {
    param_3 = (uint)*(ushort *)(&DAT_00473ea4 + ((*pbVar1 ^ param_3) & 0xff) * 2) ^ param_3 >> 8;
    pbVar1 = pbVar1 + 1;
  }
  return param_3;
}


