/* 800181b4 FUN_800181b4 */

void FUN_800181b4(undefined4 param_1)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_80017fd0(0x1c);
  if (piVar1 != (int *)0x0) {
    *(undefined4 *)*piVar1 = 0x4c495354;
    *(undefined4 *)(*piVar1 + 0x14) = 0;
    *(undefined4 *)(*piVar1 + 0xc) = 0;
    *(undefined4 *)(*piVar1 + 0x10) = param_1;
    *(undefined4 *)(*piVar1 + 4) = 10;
    *(undefined4 *)(*piVar1 + 8) = 4;
  }
  return;
}


