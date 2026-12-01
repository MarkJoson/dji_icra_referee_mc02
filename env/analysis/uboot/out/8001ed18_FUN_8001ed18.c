/* 8001ed18 FUN_8001ed18 */

void FUN_8001ed18(ushort param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  
  if ((param_1 != 0xffff) && (param_1 != 0xfff)) {
    FUN_800232a8(param_2,DAT_8002abb4 + -0x6808,param_1 & 0xfff);
    return;
  }
  pcVar2 = (char *)(DAT_8002abb4 + -0x69bc);
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    *param_2 = cVar1;
    param_2 = param_2 + 1;
  } while (cVar1 != '\0');
  return;
}


