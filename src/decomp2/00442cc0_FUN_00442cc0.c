/* 00442cc0 FUN_00442cc0 */

undefined4 FUN_00442cc0(undefined *param_1)

{
  __off_t _Var1;
  ssize_t sVar2;
  __off_t local_20;
  int local_1c;
  undefined4 local_18;
  
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  if (param_1 == (undefined *)0x0) {
    param_1 = &DAT_01897890;
  }
  if (-1 < *(int *)(param_1 + 0x40)) {
    while (_Var1 = lseek(*(int *)(param_1 + 0x40),local_20,0), -1 < _Var1) {
      sVar2 = read(*(int *)(param_1 + 0x40),&local_20,0xc);
      if (sVar2 < 1) {
        return 0;
      }
      if (local_20 != _Var1 + local_1c) {
        local_20 = _Var1 + local_1c;
        _Var1 = lseek(*(int *)(param_1 + 0x40),_Var1,0);
        if (_Var1 < 0) {
          return 0xffffffff;
        }
        write(*(int *)(param_1 + 0x40),&local_20,0xc);
      }
    }
  }
  return 0xffffffff;
}


