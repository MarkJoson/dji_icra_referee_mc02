/* 80018cc0 FUN_80018cc0 */

bool FUN_80018cc0(byte *param_1)

{
  byte bVar1;
  bool bVar2;
  
  if (param_1 == (byte *)0x0) {
    bVar2 = false;
  }
  else {
    bVar2 = false;
    if ((PTR_DAT_8002ada4[*param_1] & 3) != 0) {
      param_1 = param_1 + 1;
      while( true ) {
        while (bVar1 = *param_1, (PTR_DAT_8002ada4[bVar1] & 7) != 0) {
          param_1 = param_1 + 1;
        }
        if (bVar1 != 0x5f) break;
        param_1 = param_1 + 1;
      }
      bVar2 = bVar1 == 0x3d;
    }
  }
  return bVar2;
}


