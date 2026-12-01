/* 80022490 FUN_80022490 */

char * FUN_80022490(char *param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  
  cVar2 = *param_1;
  pcVar1 = param_1;
  while (pcVar1 = pcVar1 + 1, cVar2 != '\0') {
    cVar2 = *pcVar1;
  }
  while( true ) {
    cVar2 = *param_2;
    pcVar1[-1] = cVar2;
    if (cVar2 == '\0') break;
    pcVar1 = pcVar1 + 1;
    param_2 = param_2 + 1;
  }
  return param_1;
}


