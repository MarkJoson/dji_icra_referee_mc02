/* 0042c5c0 FUN_0042c5c0 */

void FUN_0042c5c0(uint param_1)

{
  void *pvVar1;
  undefined4 uVar2;
  undefined *__src;
  int iVar3;
  int iVar4;
  
  if (param_1 == 5) {
    __src = &DAT_0044a64c;
  }
  else if (param_1 < 6) {
    if (param_1 == 2) {
      __src = &DAT_0044aa24;
    }
    else if (param_1 < 3) {
      if (param_1 != 1) {
        return;
      }
      __src = &DAT_0044a794;
    }
    else if (param_1 == 3) {
      __src = &DAT_0044a8dc;
    }
    else {
      if (param_1 != 4) {
        return;
      }
      __src = &DAT_0044a504;
    }
  }
  else if (param_1 == 0x42) {
    __src = &DAT_0044a12c;
  }
  else if (param_1 < 0x43) {
    if (param_1 != 0x41) {
      return;
    }
    __src = &DAT_0044a274;
  }
  else if (param_1 == 0x43) {
    __src = &DAT_00449fe4;
  }
  else {
    if (param_1 != 0x80) {
      return;
    }
    __src = &DAT_0044a3bc;
  }
  pvVar1 = memcpy(workCfgTab,__src,0x145);
  iVar3 = 0;
  do {
    iVar4 = iVar3 + 1;
    uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)pvVar1 + iVar3 * 0xc + 0xcb));
    *(undefined4 *)((int)pvVar1 + iVar3 * 0xc + 0xcb) = uVar2;
    uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)pvVar1 + iVar3 * 0xc + 0xcf));
    *(undefined4 *)((int)pvVar1 + iVar3 * 0xc + 0xcf) = uVar2;
    uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)((int)pvVar1 + iVar3 * 0xc + 0xd3));
    *(undefined4 *)((int)pvVar1 + iVar3 * 0xc + 0xd3) = uVar2;
    iVar3 = iVar4;
  } while (iVar4 != 10);
  return;
}


