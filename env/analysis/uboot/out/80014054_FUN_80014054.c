/* 80014054 FUN_80014054 */

uint FUN_80014054(char *param_1)

{
  char cVar1;
  uint uVar2;
  
  uVar2 = 0;
  while( true ) {
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    if (cVar1 == 0) break;
    uVar2 = uVar2 + (int)cVar1;
  }
  return uVar2 + ((uVar2 & 0xff) >> 6) & 0x3f;
}


