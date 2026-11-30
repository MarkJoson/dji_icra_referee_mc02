/* 00444550 FUN_00444550 */

bool FUN_00444550(int_u *param_1,int param_2)

{
  char cVar1;
  int iVar2;
  size_t sVar3;
  char *__s;
  
  if (param_2 == 0) {
    if (*param_1 != 0) {
      return false;
    }
    if (param_1[2] == 0) goto LAB_0044459c;
  }
  else if (*param_1 == 0) {
    if (param_1[2] != 0) {
      return false;
    }
LAB_0044459c:
    if (*(char *)(param_1 + 3) != -1) {
      return false;
    }
    goto LAB_004445d4;
  }
  iVar2 = FUN_00444020(param_1);
  if (iVar2 == 0) {
    return false;
  }
LAB_004445d4:
  cVar1 = *(char *)(param_1 + 8);
  __s = (char *)param_1[9];
  if (cVar1 == -1) {
    if (__s != (char *)0x0) {
      return false;
    }
  }
  else {
    if (__s == (char *)0x0) {
      return false;
    }
    sVar3 = strlen(__s);
    if (0x1e < sVar3) {
      return false;
    }
  }
  return *(char *)(param_1 + 3) != -1 || cVar1 != -1;
}


