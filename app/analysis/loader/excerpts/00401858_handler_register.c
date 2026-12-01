/* 00401858 FUN_00401858 */

undefined4 FUN_00401858(undefined2 param_1,undefined4 param_2)

{
  int iVar1;
  undefined2 *puVar2;
  
  if ((*(short *)PTR_DAT_004018fc == 0) && (*(int *)(PTR_DAT_004018fc + 4) == 0)) {
    iVar1 = 0;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 8) == 0) && (*(int *)(PTR_DAT_004018fc + 0xc) == 0)) {
    iVar1 = 1;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 0x10) == 0) && (*(int *)(PTR_DAT_004018fc + 0x14) == 0)) {
    iVar1 = 2;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 0x18) == 0) && (*(int *)(PTR_DAT_004018fc + 0x1c) == 0)) {
    iVar1 = 3;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 0x20) == 0) && (*(int *)(PTR_DAT_004018fc + 0x24) == 0)) {
    iVar1 = 4;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 0x28) == 0) && (*(int *)(PTR_DAT_004018fc + 0x2c) == 0)) {
    iVar1 = 5;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 0x30) == 0) && (*(int *)(PTR_DAT_004018fc + 0x34) == 0)) {
    iVar1 = 6;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 0x38) == 0) && (*(int *)(PTR_DAT_004018fc + 0x3c) == 0)) {
    iVar1 = 7;
  }
  else if ((*(short *)(PTR_DAT_004018fc + 0x40) == 0) && (*(int *)(PTR_DAT_004018fc + 0x44) == 0)) {
    iVar1 = 8;
  }
  else {
    if ((*(short *)(PTR_DAT_004018fc + 0x48) != 0) || (*(int *)(PTR_DAT_004018fc + 0x4c) != 0)) {
      return 1;
    }
    iVar1 = 9;
  }
  puVar2 = (undefined2 *)(PTR_DAT_004018fc + iVar1 * 8);
  *puVar2 = param_1;
  *(undefined4 *)(puVar2 + 2) = param_2;
  return 0;
}


