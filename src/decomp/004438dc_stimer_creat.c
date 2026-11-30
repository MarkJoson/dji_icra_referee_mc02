/* 004438dc stimer_creat */

undefined4 *
stimer_creat(undefined4 param_1,uint param_2,undefined1 param_3,undefined4 param_4,
            undefined4 param_5)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  puVar2 = (undefined4 *)heap_malloc(0x28);
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    if (DAT_0189790c == 0) {
      DAT_0189790c = 1;
      iVar3 = dbgv("pcreate",(unsigned)(FUN_004437a0)), pthread_create((pthread_t *)&DAT_018978f0,(pthread_attr_t *)0x0,FUN_004437a0,
                             (void *)0x0);
      if (iVar3 != 0) {
        return (undefined4 *)0x0;
      }
    }
    uVar1 = DAT_0048a584;
    puVar2[2] = param_1;
    if (uVar1 == 0) {
      trap(0x1c00);
    }
    *(undefined1 *)((int)puVar2 + 0x11) = 1;
    puVar2[3] = param_4;
    *(undefined1 *)(puVar2 + 4) = param_3;
    puVar2[9] = param_5;
    iVar3 = param_2 / uVar1 + (uint)(param_2 % uVar1 != 0);
    puVar2[6] = iVar3;
    puVar2[5] = iVar3;
    pthread_mutex_lock((pthread_mutex_t *)&DAT_018978f4);
    *(undefined4 **)(PTR_LOOP_0048a590 + 4) = puVar2;
    *puVar2 = PTR_LOOP_0048a590;
    puVar2[1] = &PTR_LOOP_0048a590;
    PTR_LOOP_0048a590 = (undefined *)puVar2;
    pthread_mutex_unlock((pthread_mutex_t *)&DAT_018978f4);
  }
  return puVar2;
}


