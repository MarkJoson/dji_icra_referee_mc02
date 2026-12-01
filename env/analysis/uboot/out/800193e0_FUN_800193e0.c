/* 800193e0 FUN_800193e0 */

/* WARNING: Removing unreachable block (ram,0x80019408) */

void FUN_800193e0(uint param_1)

{
  char *pcVar1;
  
  *(undefined1 *)(DAT_8002abb4 + -0x4913) = 0;
  pcVar1 = (char *)(DAT_8002abb4 + -0x4914);
  while( true ) {
    *pcVar1 = (char)(param_1 % 10) + '0';
    if (param_1 / 10 == 0) break;
    pcVar1 = pcVar1 + -1;
    param_1 = param_1 / 10;
  }
  return;
}


