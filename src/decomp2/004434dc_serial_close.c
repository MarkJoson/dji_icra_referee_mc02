/* 004434dc serial_close */

int serial_close(int param_1)

{
  int iVar1;
  
  iVar1 = close(param_1);
  return iVar1 >> 0x1f;
}


