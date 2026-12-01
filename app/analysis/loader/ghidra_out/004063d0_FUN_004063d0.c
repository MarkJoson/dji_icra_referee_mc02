/* 004063d0 FUN_004063d0 */

undefined4 FUN_004063d0(void)

{
  undefined4 uVar1;
  int iVar2;
  void *__src;
  char cVar3;
  byte bVar4;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  bVar4 = 0;
  cVar3 = '\x01';
  do {
    pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_00406464);
    uVar1 = FUN_00407e88();
    iVar2 = FUN_00406854(uVar1,0x28);
    while( true ) {
      if (iVar2 == 0) {
        uVar1 = FUN_00407e88();
        cVar3 = FUN_004068bc(uVar1,PTR_DAT_00406468,10);
      }
      pthread_mutex_unlock((pthread_mutex_t *)PTR_DAT_00406464);
      local_38 = 0;
      local_34 = 0;
      local_30 = 0;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = 0;
      local_1c = 0;
      local_18 = 0;
      local_14 = 0;
      __src = (void *)FUN_00407e88();
      memcpy(&local_38,__src,0x28);
      iVar2 = memcmp(&local_38,PTR_DAT_00406468,0x28);
      if ((iVar2 == 0) || (2 < bVar4)) break;
      bVar4 = bVar4 + 1;
      pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_00406464);
      uVar1 = FUN_00407e88();
      iVar2 = FUN_00406854(uVar1,0x28);
      cVar3 = '\x01';
    }
  } while (cVar3 != '\0');
  return 0;
}


