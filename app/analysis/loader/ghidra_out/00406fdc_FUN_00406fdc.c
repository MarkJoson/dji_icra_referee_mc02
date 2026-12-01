/* 00406fdc FUN_00406fdc */

void FUN_00406fdc(void)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  ssize_t sVar5;
  uint uVar6;
  undefined1 auStack_488 [1024];
  fd_set fStack_88;
  
  puVar1 = PTR_DAT_0040716c;
  memset(&fStack_88,0,0x80);
  uVar6 = *(uint *)puVar1;
  if ((int)uVar6 < 0) {
    uVar6 = 0;
  }
  else {
    fStack_88.fds_bits[uVar6 >> 5] = fStack_88.fds_bits[uVar6 >> 5] | 1 << (uVar6 & 0x1f);
  }
  uVar2 = *(uint *)(puVar1 + 4);
  if ((-1 < (int)uVar2) &&
     (fStack_88.fds_bits[uVar2 >> 5] = fStack_88.fds_bits[uVar2 >> 5] | 1 << (uVar2 & 0x1f),
     (int)uVar6 < (int)uVar2)) {
    uVar6 = uVar2;
  }
  uVar2 = *(uint *)(puVar1 + 8);
  if (((int)uVar2 < 0) ||
     (fStack_88.fds_bits[uVar2 >> 5] = fStack_88.fds_bits[uVar2 >> 5] | 1 << (uVar2 & 0x1f),
     (int)uVar2 <= (int)uVar6)) {
    iVar3 = select(uVar6 + 1,&fStack_88,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
  }
  else {
    iVar3 = select(uVar2 + 1,&fStack_88,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
  }
  if (iVar3 == -1) {
    printf(PTR_s_com_read_select_error_00407170);
  }
  uVar6 = *(uint *)(puVar1 + 4);
  if (0 < (int)uVar6) {
    if ((fStack_88.fds_bits[uVar6 >> 5] >> (uVar6 & 0x1f) & 1U) != 0) {
      fStack_88.fds_bits[uVar6 >> 5] = ~(1 << (uVar6 & 0x1f)) & fStack_88.fds_bits[uVar6 >> 5];
      sVar5 = read(uVar6,auStack_488,0x400);
      if (*(code **)PTR_DAT_0040717c != (code *)0x0) {
        (**(code **)PTR_DAT_0040717c)(auStack_488,sVar5,3);
      }
    }
  }
  uVar6 = *(uint *)puVar1;
  if (0 < (int)uVar6) {
    if ((fStack_88.fds_bits[uVar6 >> 5] >> (uVar6 & 0x1f) & 1U) != 0) {
      fStack_88.fds_bits[uVar6 >> 5] = ~(1 << (uVar6 & 0x1f)) & fStack_88.fds_bits[uVar6 >> 5];
      sVar5 = read(uVar6,auStack_488,0x400);
      if (*(code **)PTR_DAT_00407178 != (code *)0x0) {
        (**(code **)PTR_DAT_00407178)(auStack_488,sVar5,0);
      }
    }
  }
  uVar6 = *(uint *)(puVar1 + 8);
  if (0 < (int)uVar6) {
    if ((fStack_88.fds_bits[uVar6 >> 5] >> (uVar6 & 0x1f) & 1U) != 0) {
      fStack_88.fds_bits[uVar6 >> 5] = ~(1 << (uVar6 & 0x1f)) & fStack_88.fds_bits[uVar6 >> 5];
      uVar4 = FUN_004073e4(auStack_488,0x400);
      if (*(code **)PTR_DAT_00407174 != (code *)0x0) {
        (**(code **)PTR_DAT_00407174)(auStack_488,uVar4,1);
        return;
      }
    }
  }
  return;
}


