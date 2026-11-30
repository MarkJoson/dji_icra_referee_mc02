/* 004152cc CommonShortPressUp */

void CommonShortPressUp(int param_1)

{
  char cVar1;
  
  cVar1 = *(byte *)(param_1 + 4) - 1;
  if (*(byte *)(param_1 + 4) < 2) {
    cVar1 = *(char *)(param_1 + 5);
  }
  *(char *)(param_1 + 4) = cVar1;
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  return;
}


