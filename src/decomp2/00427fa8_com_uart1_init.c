/* 00427fa8 com_uart1_init */

int com_uart1_init(void)

{
  int iVar1;
  char *pcVar2;
  
  DAT_00489880 = serial_open("/dev/ttyATH0");
  if (DAT_00489880 < 0) {
    pcVar2 = "open usart1 err";
  }
  else {
    iVar1 = serial_setup(DAT_00489880,2000000,8,0x4e,1);
    if (-1 < iVar1) {
      return DAT_00489880;
    }
    pcVar2 = "setup usart1 err";
  }
  err_quit(pcVar2);
  return DAT_00489880;
}


