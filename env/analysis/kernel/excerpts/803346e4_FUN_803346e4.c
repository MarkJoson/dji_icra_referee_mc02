/* 803346e4 FUN_803346e4 */

void FUN_803346e4(char *param_1)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  pcVar2 = s_Unknown_8031f504;
  iVar3 = 0x40;
  do {
    cVar1 = *param_1;
    iVar3 = iVar3 + -1;
    *pcVar2 = cVar1;
    pcVar2 = pcVar2 + 1;
    if (cVar1 == '\0') break;
    param_1 = param_1 + 1;
  } while (iVar3 != 0);
  FUN_8027b198(&DAT_802d37b4,s_Unknown_8031f504);
  return;
}


