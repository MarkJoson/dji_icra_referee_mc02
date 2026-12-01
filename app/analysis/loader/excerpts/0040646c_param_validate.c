/* 0040646c FUN_0040646c */

undefined4 FUN_0040646c(void)

{
  bool bVar1;
  undefined *__dest;
  void *pvVar2;
  undefined4 uVar3;
  int iVar4;
  char cVar5;
  undefined *puVar6;
  byte bVar7;
  pthread_mutexattr_t local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  pthread_mutexattr_init(&local_38);
  pthread_mutexattr_settype(&local_38,2);
  pthread_mutex_init((pthread_mutex_t *)PTR_DAT_00406584,&local_38);
  __dest = PTR_DAT_00406588;
  pvVar2 = (void *)FUN_00407e88();
  memcpy(__dest,pvVar2,0x28);
  puVar6 = PTR_DAT_00406590;
  iVar4 = DAT_0040658c;
  if (*(int *)__dest == DAT_0040658c) {
    if ((int)*(void **)(__dest + 0x14) - 1U < 0xfffe) {
      memcpy(PTR_DAT_00406590,*(void **)(__dest + 0x14),0xc);
      if ((iVar4 == *(int *)puVar6) && ((byte)puVar6[8] < 0x10)) {
        return 0;
      }
      bVar1 = false;
      goto LAB_004064c0;
    }
    bVar1 = false;
  }
  else {
    *(undefined4 *)(__dest + 4) = 0xffffffff;
    *(int *)__dest = iVar4;
    __dest[8] = 1;
    *(undefined4 *)(__dest + 0xc) = 0;
    *(undefined4 *)(__dest + 0x10) = 0;
    *(undefined4 *)(__dest + 0x14) = 0;
    __dest[9] = 0;
    bVar1 = true;
  }
  puVar6 = PTR_DAT_00406590;
  *(undefined4 *)PTR_DAT_00406590 = 0;
  *(undefined4 *)(puVar6 + 4) = 0;
  *(undefined4 *)(puVar6 + 8) = 0;
LAB_004064c0:
  puVar6[8] = 0;
  if (!bVar1) {
    return 0;
  }
  cVar5 = '\x01';
  bVar7 = 0;
  do {
    pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_00406584);
    uVar3 = FUN_00407e88();
    iVar4 = FUN_00406854(uVar3,0x28);
    while( true ) {
      if (iVar4 == 0) {
        uVar3 = FUN_00407e88();
        cVar5 = FUN_004068bc(uVar3,PTR_DAT_00406588,10);
      }
      pthread_mutex_unlock((pthread_mutex_t *)PTR_DAT_00406584);
      local_38.__align = 0;
      local_34 = 0;
      local_30 = 0;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = 0;
      local_1c = 0;
      local_18 = 0;
      local_14 = 0;
      pvVar2 = (void *)FUN_00407e88();
      memcpy(&local_38,pvVar2,0x28);
      iVar4 = memcmp(&local_38,PTR_DAT_00406588,0x28);
      if ((iVar4 == 0) || (2 < bVar7)) break;
      bVar7 = bVar7 + 1;
      pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_00406584);
      uVar3 = FUN_00407e88();
      iVar4 = FUN_00406854(uVar3,0x28);
      cVar5 = '\x01';
    }
  } while (cVar5 != '\0');
  return 0;
}


