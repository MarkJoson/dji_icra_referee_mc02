/* 00431fa8 oled_draw_point */

void oled_draw_point(char param_1,byte param_2,uint param_3,char param_4)

{
  uint uVar1;
  byte *pbVar2;
  undefined *puVar3;
  byte bVar4;
  
  if ((-1 < (char)param_2) && (uVar1 = (param_3 & 0xff) >> 3, (param_3 & 0xff) < 0x40)) {
    bVar4 = (byte)(1 << (param_3 & 7));
    if (param_4 == '\0') {
      if (param_1 == '\0') {
        puVar3 = &DAT_00492760;
      }
      else {
        puVar3 = &DAT_00492360;
      }
      pbVar2 = puVar3 + (uint)param_2 * 8 + uVar1;
      bVar4 = ~bVar4 & *pbVar2;
    }
    else {
      if (param_1 == '\0') {
        puVar3 = &DAT_00492760;
      }
      else {
        puVar3 = &DAT_00492360;
      }
      pbVar2 = puVar3 + (uint)param_2 * 8 + uVar1;
      bVar4 = bVar4 | *pbVar2;
    }
    *pbVar2 = bVar4;
  }
  return;
}


