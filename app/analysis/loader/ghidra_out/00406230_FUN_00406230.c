/* 00406230 FUN_00406230 */

void FUN_00406230(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 auStack_18 [16];
  
  puVar1 = PTR_DAT_004062d8;
  iVar2 = FUN_00406708(*(undefined2 *)PTR_DAT_004062d8);
  if (iVar2 == 2) {
    FUN_004066a8(*(undefined2 *)puVar1,100);
    iVar2 = FUN_004063c8();
    if (*(char *)(iVar2 + 10) == '\0') {
      iVar2 = FUN_004063c8();
      uVar3 = *(undefined4 *)(iVar2 + 0x10);
      iVar2 = FUN_004063c8();
      FUN_00407fb0(auStack_18,uVar3,*(undefined4 *)(iVar2 + 0xc));
      iVar2 = FUN_004063c8();
      iVar2 = memcmp(auStack_18,(void *)(iVar2 + 0x18),0x10);
      if (iVar2 == 0) {
        *PTR_DAT_004062dc = 6;
        FUN_00408118(6,0,0);
        pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_004062e0);
        FUN_0040662c();
        FUN_00406954();
        pthread_mutex_unlock((pthread_mutex_t *)PTR_DAT_004062e0);
        return;
      }
      iVar2 = FUN_004063c8();
      *(undefined1 *)(iVar2 + 10) = 1;
      FUN_004063d0();
    }
    if ((byte)(*PTR_DAT_004062dc - 1) < 5) {
      *PTR_DAT_004062dc = 0;
      FUN_00408118(7,0,0);
    }
  }
  return;
}


