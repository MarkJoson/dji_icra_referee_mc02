/* 80013f38 FUN_80013f38 */

void FUN_80013f38(undefined1 param_1)

{
  undefined1 *puVar1;
  
  if (*(int *)(DAT_8002abb4 + -0x4d94) == 0) {
    puVar1 = *(undefined1 **)(DAT_8002abb4 + -0x4da0);
    *(undefined1 **)(DAT_8002abb4 + -0x4da0) = puVar1 + 1;
    *puVar1 = param_1;
    *DAT_8002ac90 = *DAT_8002ac90 + -1;
  }
  return;
}


