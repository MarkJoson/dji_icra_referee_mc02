/* 0044057c tea_init_ctx_iv */

void tea_init_ctx_iv(void *param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  void *pvVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_28 (*( undefined1 (*)[16] )( __frame + 0 ))
#define local_18 (*( undefined1 (*)[16] )( __frame + 16 ))

  puVar7 = (undefined1 *)(param_2 + 3);
  puVar2 = local_18;
  puVar5 = local_28;
  puVar6 = (undefined1 *)(param_3 + 3);
  do {
    puVar3 = puVar2 + 4;
    *puVar2 = *puVar7;
    puVar2[1] = puVar7[-1];
    puVar2[2] = puVar7[-2];
    puVar1 = puVar7 + -3;
    puVar7 = puVar7 + 4;
    puVar2[3] = *puVar1;
    *puVar5 = *puVar6;
    puVar5[1] = puVar6[-1];
    puVar5[2] = puVar6[-2];
    puVar5[3] = puVar6[-3];
    puVar2 = puVar3;
    puVar5 = puVar5 + 4;
    puVar6 = puVar6 + 4;
  } while (puVar3 != local_18 + 0x10);
  pvVar4 = memcpy(param_1,local_18,0x10);
  memcpy((void *)((int)pvVar4 + 0x10),local_28,8);
  return;
}


