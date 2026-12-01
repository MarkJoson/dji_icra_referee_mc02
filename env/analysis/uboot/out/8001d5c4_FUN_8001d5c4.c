/* 8001d5c4 FUN_8001d5c4 */

undefined4 * FUN_8001d5c4(int param_1,int param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  puVar3 = *(undefined4 **)(DAT_8002abb4 + -0x5c98);
  uVar4 = puVar3[1];
  puVar1 = (undefined4 *)FUN_8001cf14(param_1 * param_2);
  if (param_1 < 0) {
    puVar1 = (undefined4 *)0x0;
  }
  else if (puVar1 == (undefined4 *)0x0) {
    puVar1 = (undefined4 *)0x0;
  }
  else {
    uVar2 = puVar1[-1] & 0xfffffffc;
    if (puVar3 == puVar1 + -2) {
      uVar4 = uVar4 & 0xfffffffc;
      if (uVar4 < uVar2) {
        uVar2 = uVar4;
      }
    }
    uVar2 = uVar2 - 4;
    if (uVar2 < 0x25) {
      puVar3 = puVar1;
      if (0x13 < uVar2) {
        *puVar1 = 0;
        puVar1[1] = 0;
        if (uVar2 < 0x1c) {
          puVar3 = puVar1 + 2;
        }
        else {
          puVar1[2] = 0;
          puVar1[3] = 0;
          if (uVar2 == 0x24) {
            puVar1[4] = 0;
            puVar3 = puVar1 + 6;
            puVar1[5] = 0;
          }
          else {
            puVar3 = puVar1 + 4;
          }
        }
      }
      *puVar3 = 0;
      puVar3[1] = 0;
      puVar3[2] = 0;
    }
    else {
      FUN_80022610(puVar1,0);
    }
  }
  return puVar1;
}


