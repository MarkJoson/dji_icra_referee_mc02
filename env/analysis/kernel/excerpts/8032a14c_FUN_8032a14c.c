/* 8032a14c FUN_8032a14c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8032a14c(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  
  if (_DAT_80382250 - 1U < 3) {
    _DAT_80382248 = 40000000;
    uVar1 = *_DAT_80382244;
    _DAT_8038217c = (((uVar1 & 0xff) >> 3) + 1) * 40000000;
    _DAT_80382170 = _DAT_8038217c / (((uVar1 & 0x3ffff) >> 0x10) + 1);
    _DAT_8038217c = _DAT_8038217c / (((uVar1 & 0xfffff) >> 0x12) + 1);
    _DAT_803822b0 = _DAT_80382170 / ((((uVar1 & 0x7fffff) >> 0x14) + 1) * 2);
    _DAT_80382168 = _DAT_803822b0;
    _DAT_803822b4 = _DAT_803822b0;
    goto LAB_8032a47c;
  }
  if (_DAT_80382250 - 4U < 3) {
    uVar1 = *_DAT_80382244;
    iVar2 = (uVar1 & 0x3ff) * 5000000;
    _DAT_80382170 = (uVar1 & 0x3fff) >> 10;
  }
  else {
    if (1 < _DAT_80382250 - 7U) {
      if (_DAT_80382250 - 9U < 2) {
        if ((*(uint *)(_DAT_8038224c + 0xac) & 1) == 0) {
          _DAT_80382248 = 25000000;
        }
        else {
          _DAT_80382248 = 40000000;
        }
        uVar1 = _DAT_80382244[2];
        if ((uVar1 & 4) == 0) {
          uVar3 = *_DAT_80382244;
          uVar4 = (uVar3 & 0x3ffffff) >> 0x17;
          if (uVar4 == 0) {
            uVar4 = 1;
          }
          _DAT_80382168 =
               (_DAT_80382248 / ((uVar3 & 0x1fffff) >> 0x10)) * ((uVar3 & 0xffff) >> 10) >> uVar4;
          _DAT_80382170 = _DAT_80382168 / (((uVar1 & 0x7f) >> 5) + 1);
          _DAT_8038217c = _DAT_80382168 / (((uVar1 & 0xfff) >> 10) + 1);
          _DAT_80382168 = _DAT_80382168 / (((uVar1 & 0x3ffff) >> 0xf) + 1);
        }
        else {
          _DAT_80382168 = _DAT_80382248;
          _DAT_80382170 = _DAT_80382248;
          _DAT_8038217c = _DAT_80382248;
        }
        _DAT_803822b4 = _DAT_80382168;
        _DAT_803822b0 = _DAT_80382248;
        goto LAB_8032a47c;
      }
      if (_DAT_80382250 - 0xbU < 3) {
        if ((*(uint *)(_DAT_8038224c + 0xb0) & 0x10) == 0) {
          _DAT_80382248 = 25000000;
        }
        else {
          _DAT_80382248 = 40000000;
        }
        if ((int)(_DAT_b81161c4 << 1) < 0) {
          uVar1 = (_DAT_b81161c4 & 0xffff) >> 0xd;
          uVar7 = 0x40000;
          uVar4 = (_DAT_b81161c0 & 0x7ffffff) >> 0x12;
          uVar3 = _DAT_b81161c0 & 0x3ffff;
          uVar5 = _DAT_b81161c0 >> 0x1b;
        }
        else {
          uVar7 = 0x40;
          uVar3 = *_DAT_80382244;
          uVar1 = (uVar3 & 0x1fffff) >> 0x13;
          uVar5 = (uVar3 & 0x1ffff) >> 0xc;
          uVar4 = (uVar3 & 0xfff) >> 6;
          uVar3 = uVar3 & 0x3f;
        }
        uVar1 = FUN_8032a078(uVar5,uVar4,uVar3,uVar7,uVar1);
        if ((int)(_DAT_b8116244 << 1) < 0) {
          uVar4 = (_DAT_b8116244 & 0xffff) >> 0xd;
          uVar7 = 0x40000;
          uVar3 = (_DAT_b8116240 & 0x7ffffff) >> 0x12;
          uVar5 = _DAT_b8116240 & 0x3ffff;
          uVar6 = _DAT_b8116240 >> 0x1b;
        }
        else {
          uVar7 = 0x400;
          uVar5 = _DAT_80382244[1];
          uVar4 = (uVar5 & 0x3ffffff) >> 0x17;
          uVar6 = (uVar5 & 0x1fffff) >> 0x10;
          uVar3 = (uVar5 & 0xffff) >> 10;
          uVar5 = uVar5 & 0x3ff;
        }
        _DAT_80382168 = FUN_8032a078(uVar6,uVar3,uVar5,uVar7,uVar4);
        uVar4 = _DAT_80382244[2];
        if ((uVar4 & 4) == 0) {
          _DAT_80382170 = _DAT_80382168;
          if ((int)(uVar4 << 0xb) < 0) {
            _DAT_80382170 = uVar1;
          }
          _DAT_80382170 = _DAT_80382170 / (((uVar4 & 0x3ff) >> 5) + 1);
        }
        else {
          _DAT_80382170 = _DAT_80382248;
        }
        if ((uVar4 & 8) == 0) {
          _DAT_8038217c = uVar1;
          if ((int)(uVar4 << 10) < 0) {
            _DAT_8038217c = _DAT_80382168;
          }
          _DAT_8038217c = _DAT_8038217c / (((uVar4 & 0x7fff) >> 10) + 1);
        }
        else {
          _DAT_8038217c = _DAT_80382248;
        }
        if ((uVar4 & 0x10) == 0) {
          uVar3 = ((uVar4 & 0xfffff) >> 0xf) + 1;
          if ((int)(uVar4 << 7) < 0) {
            _DAT_80382168 = _DAT_80382168 / uVar3;
          }
          else {
            _DAT_80382168 = uVar1 / uVar3;
          }
        }
        else {
          _DAT_80382168 = _DAT_80382248;
        }
        _DAT_803822b4 = _DAT_80382248;
        _DAT_803822b0 = _DAT_80382248;
        FUN_80094138(0xb8116000);
        goto LAB_8032a47c;
      }
      if (_DAT_80382250 == 0xe) {
        if ((*(uint *)(_DAT_8038224c + 0xb0) & 0x10) == 0) {
          _DAT_80382248 = 25000000;
        }
        else {
          _DAT_80382248 = 40000000;
        }
        uVar4 = *_DAT_80382244;
        uVar1 = (uVar4 & 0x1ffff) >> 0xc;
        uVar3 = (((uVar4 & 0xfff) >> 6) * _DAT_80382248) / uVar1 +
                ((uVar4 & 0x3f) * (_DAT_80382248 >> 6)) / uVar1 >> ((uVar4 & 0x1fffff) >> 0x13);
        uVar4 = _DAT_80382244[1];
        uVar1 = (uVar4 & 0x1fffff) >> 0x10;
        uVar4 = ((uVar4 & 0x3ff) * (_DAT_80382248 >> 6)) / (uVar1 << 4) +
                (((uVar4 & 0xffff) >> 10) * _DAT_80382248) / uVar1 >> ((uVar4 & 0x3ffffff) >> 0x17);
        uVar1 = _DAT_80382244[2];
        if ((uVar1 & 4) == 0) {
          _DAT_80382170 = uVar4;
          if ((int)(uVar1 << 0xb) < 0) {
            _DAT_80382170 = uVar3;
          }
          _DAT_80382170 = _DAT_80382170 / (((uVar1 & 0x3ff) >> 5) + 1);
        }
        else {
          _DAT_80382170 = _DAT_80382248;
        }
        if ((uVar1 & 8) == 0) {
          _DAT_8038217c = uVar3;
          if ((int)(uVar1 << 10) < 0) {
            _DAT_8038217c = uVar4;
          }
          _DAT_8038217c = _DAT_8038217c / (((uVar1 & 0x7fff) >> 10) + 1);
        }
        else {
          _DAT_8038217c = _DAT_80382248;
        }
        _DAT_80382168 = _DAT_80382248;
        _DAT_803822b0 = _DAT_80382248;
        _DAT_803822b4 = _DAT_80382248;
        if ((uVar1 & 0x10) == 0) {
          uVar5 = ((uVar1 & 0xfffff) >> 0xf) + 1;
          if ((int)(uVar1 << 7) < 0) {
            _DAT_80382168 = uVar4 / uVar5;
          }
          else {
            _DAT_80382168 = uVar3 / uVar5;
          }
        }
        goto LAB_8032a47c;
      }
      if (_DAT_80382250 - 0xfU < 2) {
        iVar2 = 0x17d0000;
        if ((*(uint *)(_DAT_8038224c + 0xb0) & 0x10) == 0) goto LAB_8032a848;
        _DAT_80382248 = 40000000;
      }
      else {
        trap(0x3000);
        iVar2 = 0;
LAB_8032a848:
        _DAT_80382248 = iVar2 + 0x7840;
      }
      uVar4 = *_DAT_80382244;
      uVar1 = (uVar4 & 0x1ffff) >> 0xc;
      uVar3 = ((uVar4 & 0x3f) * _DAT_80382248) / (uVar1 << 6) +
              (((uVar4 & 0xfff) >> 6) * _DAT_80382248) / uVar1 >> ((uVar4 & 0x1fffff) >> 0x13);
      uVar4 = _DAT_80382244[1];
      uVar1 = (uVar4 & 0x1fffff) >> 0x10;
      uVar4 = ((uVar4 & 0x3ff) * _DAT_80382248) / (uVar1 << 10) +
              (((uVar4 & 0xffff) >> 10) * _DAT_80382248) / uVar1 >> ((uVar4 & 0x3ffffff) >> 0x17);
      uVar1 = _DAT_80382244[2];
      if ((uVar1 & 4) == 0) {
        _DAT_80382170 = uVar3;
        if ((int)(uVar1 << 0xb) < 0) {
          _DAT_80382170 = uVar4;
        }
        _DAT_80382170 = _DAT_80382170 / (((uVar1 & 0x3ff) >> 5) + 1);
      }
      else {
        _DAT_80382170 = _DAT_80382248;
      }
      if ((uVar1 & 8) == 0) {
        _DAT_8038217c = uVar4;
        if ((int)(uVar1 << 10) < 0) {
          _DAT_8038217c = uVar3;
        }
        _DAT_8038217c = _DAT_8038217c / (((uVar1 & 0x7fff) >> 10) + 1);
      }
      else {
        _DAT_8038217c = _DAT_80382248;
      }
      _DAT_80382168 = _DAT_80382248;
      _DAT_803822b0 = _DAT_80382248;
      _DAT_803822b4 = _DAT_80382248;
      if ((uVar1 & 0x10) == 0) {
        uVar5 = ((uVar1 & 0xfffff) >> 0xf) + 1;
        if ((int)(uVar1 << 7) < 0) {
          _DAT_80382168 = uVar4 / uVar5;
        }
        else {
          _DAT_80382168 = uVar3 / uVar5;
        }
      }
      goto LAB_8032a47c;
    }
    iVar2 = 5000000;
    uVar1 = *_DAT_80382244;
    _DAT_80382170 = uVar1 & 0x3ff;
  }
  _DAT_80382248 = 5000000;
  _DAT_80382170 = _DAT_80382170 * iVar2;
  _DAT_8038217c = _DAT_80382170 / (((uVar1 & 0xffffff) >> 0x16) + 1);
  _DAT_803822b0 = _DAT_80382170 / (uint)((1 - ((int)(uVar1 << 0xc) >> 0x1f)) * 2);
  _DAT_80382168 = _DAT_803822b0;
  _DAT_803822b4 = _DAT_803822b0;
LAB_8032a47c:
  FUN_8027b198(&DAT_802d0ba4,_DAT_80382170 / 1000000,(_DAT_80382170 / 1000) % 1000,
               _DAT_8038217c / 1000000,(_DAT_8038217c / 1000) % 1000,_DAT_80382168 / 1000000,
               (_DAT_80382168 / 1000) % 1000,_DAT_80382248 / 1000000,(_DAT_80382248 / 1000) % 1000);
  return;
}


