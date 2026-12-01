/* 800224c8 FUN_800224c8 */

char * FUN_800224c8(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar2 = param_1;
  if (param_3 != 0) {
    for (; *pcVar2 != '\0'; pcVar2 = pcVar2 + 1) {
    }
    pcVar3 = pcVar2;
    while( true ) {
      cVar1 = *param_2;
      *pcVar3 = cVar1;
      if (cVar1 == '\0') break;
      if (pcVar3 + 1 == pcVar2 + param_3) {
        pcVar3[1] = '\0';
        return param_1;
      }
      pcVar3 = pcVar3 + 1;
      param_2 = param_2 + 1;
    }
  }
  return param_1;
}


