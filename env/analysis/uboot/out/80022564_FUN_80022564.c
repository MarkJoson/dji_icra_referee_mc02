/* 80022564 FUN_80022564 */

int FUN_80022564(char *param_1,int param_2)

{
  char *pcVar1;
  
  for (pcVar1 = param_1; (pcVar1 != param_1 + param_2 && (*pcVar1 != '\0')); pcVar1 = pcVar1 + 1) {
  }
  return (int)pcVar1 - (int)param_1;
}


