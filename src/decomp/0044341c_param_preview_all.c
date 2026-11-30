/* 0044341c param_preview_all */

void param_preview_all(undefined *param_1)

{
  __off_t _Var1;
  ssize_t sVar2;
  undefined1 auStack_220 [512];
  unsigned char __pad16[16]; unsigned char __frame[28];
#define local_20 (*( __off_t (*)[5] )( __frame + 0 ))
  local_20[0] = 0;
  local_20[1] = 0;
  local_20[2] = 0;
  if (param_1 == (undefined *)0x0) {
    param_1 = &DAT_01897890;
  }
  if (-1 < *(int_u *)(param_1 + 0x40)) {
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 0x44));
    while( true ) {
      _Var1 = lseek(*(int_u *)(param_1 + 0x40),local_20[0],0);
      if (_Var1 < 0) break;
      sVar2 = read(*(int_u *)(param_1 + 0x40),local_20,0xc);
      if (sVar2 == 0) {
        pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 0x44));
        return;
      }
      sVar2 = read(*(int_u *)(param_1 + 0x40),auStack_220,0x1ff);
      if (0 < sVar2) {
        auStack_220[sVar2] = 0;
      }
    }
  }
  return;
}


