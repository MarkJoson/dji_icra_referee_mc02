/* 00439f08 set_country_code */

int set_country_code(int param_1,char param_2)

{
  int iVar1;
  char acStack_88 [64];
  char acStack_48 [64];
  
  if (param_2 == '\0') {
    memset(acStack_88,0,0x40);
    sprintf(acStack_88,"echo %d > /etc/robomaster/config/country_code",param_1);
    fix_system(acStack_88);
  }
  else {
    memset(acStack_88,0,0x40);
    sprintf(acStack_88,"fw_setenv country_code %d",param_1);
    fix_system(acStack_88);
    iVar1 = get_popen_result("fw_printenv | grep country_code | awk -F = \'{print $2}\'",acStack_48,
                             0x40,1);
    param_1 = 0;
    if (iVar1 != 0) {
      param_1 = atoi(acStack_48);
    }
  }
  return param_1;
}


