/* 004426bc get_dec_from_file */

undefined4 get_dec_from_file(char *param_1,int_u *param_2)

{
  int iVar1;
  undefined4 uVar2;
  char acStack_248 [512];
  char acStack_48 [64];
  
  if (param_1 == (char *)0x0) {
    return 0xffffffff;
  }
  sprintf(acStack_248,"cat %s",param_1);
  iVar1 = get_popen_result(acStack_248,acStack_48,0x40,1);
  uVar2 = 0xffffffff;
  if (iVar1 != 0) {
    iVar1 = atoi(acStack_48);
    *param_2 = iVar1;
    uVar2 = 0;
  }
  return uVar2;
}


