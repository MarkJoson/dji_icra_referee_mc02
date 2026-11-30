/* 00427ea4 FUN_00427ea4 */

void FUN_00427ea4(char *param_1,int param_2,int_u *param_3)

{
  int iVar1;
  char *pcVar2;
  
  pcVar2 = param_1 + param_2;
  do {
    if (param_1 == pcVar2) {
      return;
    }
    iVar1 = *param_3 + 1;
    if (*param_1 == (&DAT_004499d8)[*param_3]) {
      *param_3 = iVar1;
      if (iVar1 == 0x10) {
        set_forword_mode(0);
        return;
      }
    }
    else {
      *param_3 = 0;
    }
    param_1 = param_1 + 1;
  } while( true );
}


