/* 0042d9cc GetRobotNameStrDynamic */

undefined * GetRobotNameStrDynamic(uint param_1)

{
  char *__format;
  
  param_1 = param_1 & 0xff;
  if (param_1 < 0x65) {
    __format = "Red %d";
  }
  else {
    __format = "Blue %d";
    param_1 = param_1 - 100;
  }
  sprintf(&DAT_00491d40,__format,param_1);
  return &DAT_00491d40;
}


