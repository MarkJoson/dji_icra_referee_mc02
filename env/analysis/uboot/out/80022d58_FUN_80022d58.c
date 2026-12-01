/* 80022d58 FUN_80022d58 */

int FUN_80022d58(char *param_1)

{
  int iVar1;
  
  if (*param_1 == '-') {
    iVar1 = FUN_80022c74(param_1 + 1);
    return -iVar1;
  }
  iVar1 = FUN_80022c74();
  return iVar1;
}


