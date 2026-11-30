/* 00428048 com_uart1_write */

ssize_t com_uart1_write(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  int iVar2;
  uint uVar3;
  
  if (DAT_00489880 < 1) {
    sVar1 = -1;
  }
  else {
    sVar1 = write(DAT_00489880,param_1,param_2);
    if (DAT_004916b4 == 0) {
      DAT_004916b4 = get_systemtime_ms(1);
    }
    else {
      DAT_004916bc = sVar1 + DAT_004916bc;
      iVar2 = get_systemtime_ms(1);
      DAT_004916b0 = iVar2 - DAT_004916b4;
      if (1000 < DAT_004916b0) {
        uVar3 = DAT_004916bc;
        if (DAT_004916bc < DAT_004916b8) {
          uVar3 = DAT_004916b8;
        }
        DAT_004916b8 = uVar3;
        DAT_004916b4 = get_systemtime_ms(1);
        DAT_004916bc = 0;
      }
    }
  }
  return sVar1;
}


