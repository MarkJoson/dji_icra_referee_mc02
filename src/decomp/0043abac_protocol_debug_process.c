/* 0043abac protocol_debug_process */

void protocol_debug_process(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  undefined *puVar3;
  undefined4 *puVar4;
  undefined **ppuVar5;
  undefined **ppuVar6;
  undefined **ppuVar7;
  undefined **ppuVar8;
  undefined1 auStack_50 [24];
  unsigned char __pad16[16]; unsigned char __frame[275];
#define local_38 (*( undefined1 * )( __frame + 0 ))
#define local_37 (*( undefined4 * )( __frame + 1 ))

  undefined *local_33;
  undefined *local_2f;
  
  puVar1 = (undefined *)protocol_port_get_time();
  ppuVar6 = (undefined **)PTR_LOOP_0048a320;
  ppuVar7 = *(undefined ***)PTR_LOOP_0048a320;
  while (ppuVar6 != &PTR_LOOP_0048a320) {
    if (((ppuVar6[9] < ppuVar6[4]) && (ppuVar6[5] < puVar1 + -(int)ppuVar6[8])) &&
       (ppuVar6[0xf] < (undefined *)0x32)) {
      puVar2 = (undefined4 *)protocol_port_zalloc(0x10);
      puVar3 = ppuVar6[9];
      puVar2[3] = puVar1;
      puVar2[2] = puVar3;
      puVar4 = (undefined4 *)ppuVar6[0x13];
      ppuVar6[0x13] = (undefined *)puVar2;
      puVar2[1] = puVar4;
      *puVar2 = ppuVar6 + 0x12;
      *puVar4 = puVar2;
      local_38 = 0;
      local_37 = puVar2[2];
      local_2f = ppuVar6[2];
      local_33 = puVar1;
      protocol_sendcfg_receiver
                (auStack_50,*(undefined1 *)(ppuVar6 + 3),(uint)ppuVar6[3] >> 0x15 & 7,
                 (uint)ppuVar6[3] >> 0x10 & 0x1f);
      protocol_sendcfg_version(auStack_50,1);
      protocol_sendcfg_attr(auStack_50,*(undefined1 *)(ppuVar6 + 7),500,1,0);
      protocol_send(auStack_50,0x103,&local_38,ppuVar6[6] + 0xe);
      ppuVar6[8] = puVar1;
      ppuVar6[9] = ppuVar6[9] + 1;
      ppuVar6[0xf] = ppuVar6[0xf] + 1;
    }
    pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
    ppuVar5 = (undefined **)ppuVar6[0x12];
    ppuVar8 = *(undefined ***)ppuVar6[0x12];
    while (ppuVar5 != ppuVar6 + 0x12) {
      if (2000 < (uint)((int)puVar1 - (int)ppuVar5[3])) {
        puVar2 = (undefined4 *)ppuVar5[1];
        puVar3 = *ppuVar5;
        *(undefined4 **)(puVar3 + 4) = puVar2;
        *puVar2 = puVar3;
        protocol_port_free();
        ppuVar6[0xc] = ppuVar6[0xc] + 1;
        ppuVar6[0xf] = ppuVar6[0xf] + -1;
      }
      ppuVar5 = ppuVar8;
      ppuVar8 = (undefined **)*ppuVar8;
    }
    pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
    ppuVar6 = ppuVar7;
    ppuVar7 = (undefined **)*ppuVar7;
  }
  return;
}


