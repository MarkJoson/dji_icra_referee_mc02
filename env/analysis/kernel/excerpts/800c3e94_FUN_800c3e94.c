/* 800c3e94 FUN_800c3e94 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_800c3e94(undefined4 param_1,uint param_2,int *param_3)

{
  int iVar1;
  int unaff_gp;
  
  if (param_2 == 0x40045705) {
    FUN_801613ac(DAT_80324b6c * _DAT_8038d100,_DAT_8038d0f4 + 4);
    FUN_80160ef4(_DAT_8038d0f4 + 4);
    return 0;
  }
  if (param_2 < 0x40045706) {
    if (param_2 == 0x40045701) {
      if ((((uint)(param_3 + 1) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
        *param_3 = 0;
        return 0;
      }
      return 0xfffffff2;
    }
    if (param_2 != 0x40045702) {
      return 0xffffffe7;
    }
    iVar1 = _DAT_80382598;
  }
  else {
    if (param_2 == 0x40285700) {
      if ((((uint)(param_3 + 10) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) != 0) {
        return 0xfffffff2;
      }
      iVar1 = 0x28;
      FUN_800644c4(param_3,&DAT_802c03ec);
      if (iVar1 == 0) {
        return 0;
      }
      return 0xfffffff2;
    }
    if (param_2 == 0xc0045706) {
      if ((((uint)(param_3 + 1) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) != 0) {
        return 0xfffffff2;
      }
      iVar1 = *param_3;
      if (iVar1 < 1) {
        return 0xffffffea;
      }
      DAT_80324b6c = iVar1;
      if (_DAT_80387a4c < iVar1) {
        DAT_80324b6c = _DAT_80387a4c;
      }
      FUN_801613ac(DAT_80324b6c * _DAT_8038d100,_DAT_8038d0f4 + 4);
      FUN_80160ef4(_DAT_8038d0f4 + 4);
    }
    else if (param_2 != 0x40045707) {
      return 0xffffffe7;
    }
    iVar1 = DAT_80324b6c;
  }
  if ((((uint)(param_3 + 1) | (uint)param_3) & *(uint *)(unaff_gp + 0x18)) == 0) {
    *param_3 = iVar1;
    return 0;
  }
  return 0xfffffff2;
}


