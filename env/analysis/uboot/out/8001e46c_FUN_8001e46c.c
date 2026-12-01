/* 8001e46c FUN_8001e46c */

void FUN_8001e46c(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  int *piVar4;
  int aiStack_38 [10];
  
  piVar4 = aiStack_38;
  FUN_80022610(piVar4,0,0x24);
  puVar2 = (undefined4 *)PTR_PTR_8002ae2c;
  do {
    if ((code *)*puVar2 == (code *)0x0) {
LAB_8001e4e4:
      piVar4[4] = param_1;
      uVar3 = (uint)(&LAB_80010000 + ((piVar4[4] + 0x80000000U & 0xfffff000) - DAT_8002ae34)) &
              0xffffc000;
      *piVar4 = (int)(uVar3 - 0x90030);
      *(uint *)(uVar3 - 0x9001c) = uVar3 - 0x110054;
      *(undefined4 *)(uVar3 - 0x110070) = 0;
      *(undefined4 *)(uVar3 - 0x110074) = 0;
      *(undefined4 *)(uVar3 - 0x90018) = 0x80000000;
      *(int *)(uVar3 - 0x90014) = piVar4[4];
      *(int *)(uVar3 - 0x90030) = piVar4[2];
      FUN_80022634(uVar3 - 0x90054,piVar4,0x24);
      FUN_80010030(uVar3 - 0x110078,uVar3 - 0x90054,uVar3);
      return;
    }
    iVar1 = (*(code *)*puVar2)();
    if (iVar1 != 0) {
      FUN_8001e434();
      goto LAB_8001e4e4;
    }
    puVar2 = puVar2 + 1;
  } while( true );
}


