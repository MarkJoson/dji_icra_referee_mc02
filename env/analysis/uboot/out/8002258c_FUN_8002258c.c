/* 8002258c FUN_8002258c */

char * FUN_8002258c(char *param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (param_1 != (char *)0x0) {
    iVar2 = FUN_80022544();
    pcVar3 = (char *)FUN_8001cf14(iVar2 + 1);
    if (pcVar3 != (char *)0x0) {
      pcVar4 = pcVar3;
      do {
        cVar1 = *param_1;
        param_1 = param_1 + 1;
        *pcVar4 = cVar1;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
      return pcVar3;
    }
  }
  return (char *)0x0;
}


