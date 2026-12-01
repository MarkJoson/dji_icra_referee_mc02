/* 00408900 FUN_00408900 */

void FUN_00408900(void)

{
  undefined4 *puVar1;
  code *pcVar2;
  
  puVar1 = &DAT_0041a000;
  pcVar2 = DAT_0041a000;
  while (pcVar2 != (code *)0xffffffff) {
    puVar1 = puVar1 + -1;
    (*pcVar2)();
    pcVar2 = (code *)*puVar1;
  }
  return;
}


