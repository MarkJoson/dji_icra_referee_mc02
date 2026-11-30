#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 004437a0 FUN_004437a0 */

void FUN_004437a0(void)

{
  undefined **ppuVar1;
  undefined **ppuVar2;
  undefined **ppuVar3;
  undefined *puVar4;
  undefined4 *puVar5;
  
  do {
    pthread_mutex_lock((pthread_mutex_t *)&DAT_018978f4);
    ppuVar2 = (undefined **)PTR_LOOP_0048a590;
    ppuVar3 = *(undefined ***)PTR_LOOP_0048a590;
    while (ppuVar2 != &PTR_LOOP_0048a590) {
      puVar4 = (undefined *)0x0;
      if (ppuVar2[6] != (undefined *)0x0) {
        ppuVar2[6] = ppuVar2[6] + -1;
        puVar4 = ppuVar2[6];
      }
      if (puVar4 == (undefined *)0x0) {
        *(undefined ***)(PTR_LOOP_0048a588 + 4) = ppuVar2 + 7;
        ppuVar1 = ppuVar2 + 7;
        ppuVar2[7] = PTR_LOOP_0048a588;
        PTR_LOOP_0048a588 = (undefined *)ppuVar1;
        ppuVar2[8] = (undefined *)&PTR_LOOP_0048a588;
        if (*(char *)(ppuVar2 + 4) == '\0') {
          puVar5 = (undefined4 *)ppuVar2[1];
          *(undefined1 *)((int)ppuVar2 + 0x11) = 0;
          puVar4 = *ppuVar2;
          *(undefined4 **)(puVar4 + 4) = puVar5;
          *puVar5 = puVar4;
        }
        else {
          ppuVar2[6] = ppuVar2[5];
        }
      }
      ppuVar2 = ppuVar3;
      ppuVar3 = (undefined **)*ppuVar3;
    }
    pthread_mutex_unlock((pthread_mutex_t *)&DAT_018978f4);
    ppuVar2 = (undefined **)PTR_LOOP_0048a588;
    ppuVar3 = *(undefined ***)PTR_LOOP_0048a588;
    while (ppuVar2 != &PTR_LOOP_0048a588) {
      if (CBK(ppuVar2[2])) {
        (*(code *)ppuVar2[2])(ppuVar2 + -7);
      }
      puVar5 = (undefined4 *)ppuVar2[1];
      puVar4 = *ppuVar2;
      *(undefined4 **)(puVar4 + 4) = puVar5;
      *puVar5 = puVar4;
      ppuVar2 = ppuVar3;
      ppuVar3 = (undefined **)*ppuVar3;
    }
    usleep(DAT_0048a580);
  } while( true );
}


