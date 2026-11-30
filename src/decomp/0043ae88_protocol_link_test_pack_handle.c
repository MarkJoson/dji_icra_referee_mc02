/* 0043ae88 protocol_link_test_pack_handle */

void protocol_link_test_pack_handle(int param_1)

{
  byte bVar1;
  short sVar2;
  bool bVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  byte bVar8;
  undefined **ppuVar9;
  undefined **ppuVar10;
  undefined **ppuVar11;
  undefined *puVar12;
  undefined1 auStack_38 [24];
  
  sVar2 = *(short_u *)(param_1 + 0xd);
  if (sVar2 == 0x104) {
    ppuVar10 = *(undefined ***)PTR_LOOP_0048a320;
    ppuVar9 = (undefined **)PTR_LOOP_0048a320;
    while (ppuVar11 = ppuVar10, ppuVar9 != &PTR_LOOP_0048a320) {
      if (ppuVar9[2] == *(undefined **)(param_1 + 0x18)) {
        bVar3 = false;
        ppuVar10 = (undefined **)ppuVar9[0x12];
        ppuVar11 = *(undefined ***)ppuVar9[0x12];
        while (ppuVar10 != ppuVar9 + 0x12) {
          if (ppuVar10[2] == *(undefined **)(param_1 + 0x10)) {
            puVar12 = ppuVar9[0x10];
            ppuVar9[0xd] = ppuVar9[0xd] + *(byte *)(param_1 + 0xf);
            ppuVar9[0xb] = ppuVar9[0xb] + 1;
            ppuVar9[0xf] = ppuVar9[0xf] + -1;
            iVar4 = protocol_port_get_time();
            ppuVar9[0x10] = puVar12 + (iVar4 - *(int_u *)(param_1 + 0x14));
            uVar5 = __floatunsisf();
            uVar6 = __floatunsisf(ppuVar9[0xb]);
            puVar12 = (undefined *)__divsf3(uVar5,uVar6);
            ppuVar9[0x11] = puVar12;
            pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
            puVar12 = *ppuVar10;
            puVar7 = (undefined4 *)ppuVar10[1];
            *(undefined4 **)(puVar12 + 4) = puVar7;
            *puVar7 = puVar12;
            pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
            protocol_port_free(ppuVar10);
            bVar3 = true;
          }
          ppuVar10 = ppuVar11;
          ppuVar11 = (undefined **)*ppuVar11;
        }
        if (bVar3) {
          return;
        }
        ppuVar9[0xe] = ppuVar9[0xe] + 1;
        return;
      }
      ppuVar10 = (undefined **)*ppuVar11;
      ppuVar9 = ppuVar11;
    }
  }
  else {
    if (sVar2 == 0x103) {
      bVar8 = *(byte *)(param_1 + 0x1c);
      protocol_sendcfg_receiver
                (auStack_38,*(undefined1 *)(param_1 + 8),*(byte *)(param_1 + 9) >> 5,
                 *(byte *)(param_1 + 9) & 0x1f);
      protocol_sendcfg_version(auStack_38,1);
      if (5 < bVar8) {
        bVar8 = 5;
      }
      protocol_sendcfg_attr(auStack_38,bVar8,500,1,0);
      protocol_sendcfg_version(auStack_38,*(byte *)(param_1 + 1) >> 4);
      bVar8 = *(byte *)(param_1 + 1);
      bVar1 = *(byte *)(param_1 + 2);
      uVar5 = 0x104;
    }
    else {
      if (sVar2 != 0x105) {
        return;
      }
      test_cnt = test_cnt + 1;
      protocol_sendcfg_receiver
                (auStack_38,*(undefined1 *)(param_1 + 8),*(byte *)(param_1 + 9) >> 5,
                 *(byte *)(param_1 + 9) & 0x1f);
      protocol_sendcfg_version(auStack_38,1);
      protocol_sendcfg_attr(auStack_38,3,500,1,0);
      protocol_sendcfg_version(auStack_38,*(byte *)(param_1 + 1) >> 4);
      bVar8 = *(byte *)(param_1 + 1);
      bVar1 = *(byte *)(param_1 + 2);
      uVar5 = 0x106;
    }
    protocol_send(auStack_38,uVar5,param_1 + 0xf,(uint)bVar1 | (bVar8 & 0xf) << 8);
  }
  return;
}


