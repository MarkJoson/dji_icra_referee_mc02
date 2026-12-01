/* 00401648 FUN_00401648 */

void FUN_00401648(void)

{
  char cVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *local_14;
  
  local_14 = PTR_DAT_0040169c;
  cVar1 = '\0';
  puVar2 = PTR_DAT_004016a4;
  puVar3 = PTR_DAT_004016a0;
  do {
    FUN_00401ba8(puVar3,local_14,0x200);
    *(undefined **)(puVar2 + -10) = puVar3;
    *(undefined2 *)(puVar2 + 0x202) = 0;
    *(undefined2 *)(puVar2 + -2) = 0;
    puVar2[0x200] = 0;
    *(undefined **)(puVar2 + -6) = puVar2;
    puVar3 = puVar3 + 0x30;
    puVar2[0x204] = cVar1;
    cVar1 = cVar1 + '\x01';
    puVar2 = puVar2 + 0x210;
    local_14 = local_14 + 0x200;
  } while (cVar1 != '\x04');
  return;
}


