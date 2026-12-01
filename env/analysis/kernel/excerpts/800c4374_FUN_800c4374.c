/* 800c4374 FUN_800c4374 */

/* WARNING: Removing unreachable block (ram,0x800c4448) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_800c4374(undefined4 param_1,char *param_2,int param_3)

{
  char *pcVar1;
  char *pcVar2;
  int unaff_gp;
  
  if (param_3 != 0) {
    if (DAT_80387ef0 == '\0') {
      _DAT_8038d0fc = _DAT_8038d0fc & 0xfffffffd;
      pcVar2 = param_2;
      while (pcVar1 = pcVar2 + 1, (((uint)pcVar1 | (uint)pcVar2) & *(uint *)(unaff_gp + 0x18)) == 0)
      {
        if (*pcVar2 == 'V') {
          _DAT_8038d0fc = _DAT_8038d0fc & 0xfffffffd | 2;
        }
        if (pcVar1 == param_2 + param_3) goto LAB_800c439c;
        pcVar2 = pcVar1;
      }
      param_3 = -0xe;
    }
    else {
LAB_800c439c:
      FUN_801613ac(DAT_80324b6c * _DAT_8038d100,_DAT_8038d0f4 + 4);
      FUN_80160ef4(_DAT_8038d0f4 + 4);
    }
  }
  return param_3;
}


