/* 00401900 FUN_00401900 */

void FUN_00401900(int param_1,undefined2 param_2)

{
  code *pcVar1;
  short *psVar2;
  uint uVar3;
  
  pcVar1 = *(code **)(PTR_DAT_00401970 + 4);
  if (pcVar1 != (code *)0x0) {
    uVar3 = 0;
    do {
      while (psVar2 = (short *)(PTR_DAT_00401970 + uVar3 * 8),
            CONCAT11(*(undefined1 *)(param_1 + 0xc),*(undefined1 *)(param_1 + 0xb)) == *psVar2) {
        if (*(int *)PTR_DAT_00401974 == 0) {
          FUN_00406994();
          *(undefined4 *)PTR_DAT_00401974 = 1;
          pcVar1 = *(code **)(psVar2 + 2);
        }
        uVar3 = uVar3 + 1 & 0xff;
        (*pcVar1)(param_1,param_2);
        pcVar1 = *(code **)(PTR_DAT_00401970 + uVar3 * 8 + 4);
        if (pcVar1 == (code *)0x0) {
          return;
        }
      }
      uVar3 = uVar3 + 1 & 0xff;
      pcVar1 = *(code **)(PTR_DAT_00401970 + uVar3 * 8 + 4);
    } while (pcVar1 != (code *)0x0);
  }
  return;
}


