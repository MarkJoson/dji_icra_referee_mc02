/* 00439fbc get_country_code */

int get_country_code(void)

{
  int iVar1;
  int iVar2;
  char acStack_48 [68];
  
  iVar1 = get_popen_result("fw_printenv | grep country_code | awk -F = \'{print $2}\'",acStack_48,
                           0x40,1);
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = atoi(acStack_48);
  }
  return iVar2;
}


