/* 800c4134 FUN_800c4134 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_800c4134(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  if (_DAT_8038d0f4 == 0) {
    uVar1 = FUN_801de2d0(param_1,0x200,0);
    param_1 = param_1 + 0x10;
    uVar2 = FUN_801044f8(param_1,uVar1);
    _DAT_8038d0f4 = uVar2;
    if (((uVar2 < 0xfffff001) &&
        (uVar2 = FUN_80103f40(param_1,&DAT_802d0b98), _DAT_8038d0f8 = uVar2, uVar2 < 0xfffff001)) &&
       (uVar2 = FUN_800e8e78(uVar2), uVar2 == 0)) {
      _DAT_8038d100 = FUN_800e9008(_DAT_8038d0f8);
      if (_DAT_8038d100 == 0) {
        uVar2 = 0xffffffea;
      }
      else {
        _DAT_80387a4c = 0xffffffff / _DAT_8038d100;
        if (((int)DAT_80324b6c < 1) || ((int)_DAT_80387a4c < (int)DAT_80324b6c)) {
          DAT_80324b6c = _DAT_80387a4c;
          FUN_800ab3a8(param_1,s_timeout_value_must_be_0_<_timeou_802ea854,_DAT_80387a4c,
                       _DAT_80387a4c);
        }
        iVar3 = FUN_80160ef4(_DAT_8038d0f4);
        _DAT_80382598 = 0x20;
        if (-1 < iVar3) {
          _DAT_80382598 = 0;
        }
        uVar2 = FUN_8019f4b8(&DAT_80315984);
        if (uVar2 == 0) {
          return 0;
        }
        FUN_800fbee8(param_1,s_unable_to_register_misc_device__e_802ea888,uVar2);
      }
      FUN_800e8e70(_DAT_8038d0f8);
    }
  }
  else {
    uVar2 = 0xfffffff0;
  }
  return uVar2;
}


