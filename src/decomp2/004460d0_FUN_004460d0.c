/* 004460d0 FUN_004460d0 */

void FUN_004460d0(void)

{
  undefined4 *puVar1;
  code *pcVar2;
  
  puVar1 = &DAT_00485000;
  pcVar2 = DAT_00485000;
  while (pcVar2 != (code *)0xffffffff) {
    puVar1 = puVar1 + -1;
    (*pcVar2)();
    pcVar2 = (code *)*puVar1;
  }
  return;
}


