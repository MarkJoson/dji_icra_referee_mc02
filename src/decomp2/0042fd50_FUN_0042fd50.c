/* 0042fd50 FUN_0042fd50 */

void FUN_0042fd50(char *param_1,uint param_2,uint param_3)

{
  uint param5;
  uint param4;
  
  param4 = param_2 >> 0x10 & 0xff;
  param5 = param_2 >> 8 & 0xff;
  if (param_2 == param_3) {
    snprintf(param_1,0x100,"ps | grep \"ntpd -p %d.%d.%d.%d\" | grep -v \"grep\"",param_2 >> 0x18,
             param4,param5,param_2 & 0xff);
  }
  else {
    snprintf(param_1,0x100,"ps | grep \"ntpd -p %d.%d.%d.%d -p %d.%d.%d.%d\" | grep -v \"grep\"",
             param_2 >> 0x18,param4,param5,param_2 & 0xff,param_3 >> 0x18,param_3 >> 0x10 & 0xff,
             param_3 >> 8 & 0xff,param_3 & 0xff);
  }
  return;
}


