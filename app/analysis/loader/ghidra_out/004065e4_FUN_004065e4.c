/* 004065e4 FUN_004065e4 */

undefined4 FUN_004065e4(void)

{
  undefined *puVar1;
  pthread_mutexattr_t apStack_10 [3];
  
  puVar1 = PTR_DAT_00406620;
  *(undefined2 *)(PTR_DAT_00406620 + 8) = 0;
  *(undefined4 *)(puVar1 + 0xc) = 0;
  *(undefined2 *)(puVar1 + 0x10) = 0;
  *(undefined4 *)(puVar1 + 0x14) = 0;
  *(undefined2 *)(puVar1 + 0x18) = 0;
  *(undefined4 *)(puVar1 + 0x1c) = 0;
  *(undefined2 *)(puVar1 + 0x20) = 0;
  *(undefined4 *)(puVar1 + 0x24) = 0;
  pthread_mutexattr_init(apStack_10);
  pthread_mutexattr_settype(apStack_10,2);
  pthread_mutex_init((pthread_mutex_t *)PTR_DAT_00406624,apStack_10);
  FUN_0040683c(PTR_LAB_004065a0_1_00406628);
  return 0;
}


