/* 00442664 set_dec_to_file */

int set_dec_to_file(char *param_1,int param_2)

{
  int iVar1;
  char acStack_248 [512];
  undefined1 auStack_48 [68];
  
  if (param_1 == (char *)0x0) {
    return -1;
  }
  sprintf(acStack_248,"echo %d > %s && cat %s",param_2,param_1,param_1);
  iVar1 = get_popen_result(acStack_248,auStack_48,0x40,1);
  return -(uint)(iVar1 == 0);
}


