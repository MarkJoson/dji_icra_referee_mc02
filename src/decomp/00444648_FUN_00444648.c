/* 00444648 FUN_00444648 */

bool FUN_00444648(int_u *param_1)

{
  size_t sVar1;
  bool bVar2;
  
  if ((*param_1 == 0) || ((char *)param_1[2] == (char *)0x0)) {
    bVar2 = false;
  }
  else {
    bVar2 = false;
    sVar1 = strlen((char *)param_1[2]);
    if (((sVar1 < 0x1f) && ((char *)param_1[1] != (char *)0x0)) &&
       (sVar1 = strlen((char *)param_1[1]), sVar1 < 0x100)) {
      bVar2 = *(char *)(param_1 + 3) != -1;
    }
  }
  return bVar2;
}


