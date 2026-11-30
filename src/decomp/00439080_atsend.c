/* 00439080 atsend */

void atsend(undefined1 *param_1,char param_2)

{
  *param_1 = 3;
  ATSHA_ISendNBytes(param_1,param_2 + '\x01');
  return;
}


