/* 00406334 FUN_00406334 */

void FUN_00406334(void)

{
  undefined2 uVar1;
  pthread_mutexattr_t apStack_10 [3];
  
  pthread_mutexattr_init(apStack_10);
  pthread_mutexattr_settype(apStack_10,2);
  pthread_mutex_init((pthread_mutex_t *)PTR_DAT_00406394,apStack_10);
  uVar1 = FUN_0040664c(100);
  *(undefined2 *)PTR_DAT_00406398 = uVar1;
  *PTR_DAT_0040639c = 0;
  FUN_00404910();
  FUN_00401858(0x80,PTR_LAB_004057b0_1_004063a0);
  FUN_00401858(0x85,PTR_LAB_00405908_1_004063a4);
  FUN_00401858(0x86,PTR_LAB_00405c6c_1_004063a8);
  FUN_00401858(0x81,PTR_LAB_00405880_1_004063ac);
  FUN_00401858(0x82,PTR_LAB_00405a80_1_004063b0);
  FUN_00401858(0x83,PTR_LAB_00405974_1_004063b4);
  return;
}


