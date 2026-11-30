/* 00441360 FUN_00441360 */

void FUN_00441360(int param_1,int param_2,char *param_3,__gnuc_va_list param_4)

{
  size_t sVar1;
  char *pcVar2;
  char acStack_1010 [4100];
  
  vsnprintf(acStack_1010,0xfff,param_3,param_4);
  if (param_1 != 0) {
    sVar1 = strlen(acStack_1010);
    pcVar2 = strerror(param_2);
    snprintf(acStack_1010 + sVar1,0xfff - sVar1,": %s",pcVar2);
  }
  strcat(acStack_1010,"\r\n");
  fflush(stdout);
  fputs(acStack_1010,stderr);
  fflush((FILE *)0x0);
  return;
}


