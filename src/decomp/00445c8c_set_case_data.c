/* 00445c8c set_case_data */

void set_case_data(undefined4 param_1,int param_2)

{
  bool bVar1;
  int_u *piVar2;
  int iVar3;
  uint uVar4;
  ushort uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  byte *pbVar9;
  uint uVar10;
  byte *pbVar11;
  unsigned char __pad16[16]; unsigned char __frame[688];
#define local_188 (*( undefined4 * )( __frame + 0 ))
#define local_184 (*( undefined1 * )( __frame + 4 ))
#define local_3c (*( undefined4 * )( __frame + 332 ))
#define local_38 (*( ushort * )( __frame + 336 ))
#define local_36 (*( byte (*)[6] )( __frame + 338 ))

  undefined1 auStack_183 [295];
  undefined1 auStack_5c [24];
  undefined1 *local_44;
  ushort *local_40;

  byte *local_30;
  
  pbVar11 = (byte *)(param_2 + 0x13);
  if (DAT_0189798c == 0) {
    local_36[0] = 7;
  }
  else {
    if (*(ushort *)(param_2 + 0xf) < 0x1e) {
      iVar3 = (&DAT_01897994)[(uint)*(ushort *)(param_2 + 0xf) * 4];
      iVar8 = *(int_u *)(iVar3 + 4);
      uVar6 = (uint)*(ushort *)(param_2 + 0x11);
      if ((uVar6 < *(ushort *)(iVar3 + 0x14)) &&
         (((int)(uint)*(byte *)(*(int_u *)(iVar3 + 0xc) + (uint)(*(ushort *)(param_2 + 0x11) >> 3)) >>
           (uVar6 & 7) & 1U) != 0)) {
        uVar10 = ((uint)*(byte *)(param_2 + 2) | (*(byte *)(param_2 + 1) & 0xf) << 8) - 4 & 0xffff;
        uVar7 = uVar6;
        pbVar9 = pbVar11;
        do {
          uVar4 = (uint)*(byte *)(iVar8 + uVar7 * 0x30 + 0xc);
          if (((uVar6 < uVar7) &&
              (((int)(uint)*(byte *)(*(int_u *)(iVar3 + 0xc) + (uVar7 >> 3)) >> (uVar7 & 7) & 1U) != 0
              )) || (uVar4 == 0xff)) break;
          if (uVar4 == 10) {
            uVar4 = *pbVar9 + 1;
            if (uVar10 < uVar4) goto LAB_00445e6c;
            uVar10 = (uVar10 - 1) - (uint)*pbVar9;
          }
          else if (uVar4 < 10) {
            uVar4 = (uint)*(byte *)((int)&PTR_DAT_00474a1c + uVar4);
            bVar1 = uVar10 < uVar4;
            uVar10 = uVar10 - uVar4;
            if (bVar1) goto LAB_00445e6c;
          }
          else {
            uVar4 = 0;
          }
          uVar7 = uVar7 + 1 & 0xffff;
          pbVar9 = pbVar9 + uVar4;
          uVar10 = uVar10 & 0xffff;
        } while (uVar7 < *(ushort *)(iVar3 + 0x14));
        if (uVar10 == 0) {
          uVar6 = uVar7 - 1 & 0xffff;
          local_36[0] = 0;
        }
        else {
LAB_00445e6c:
          uVar6 = 0;
          local_36[0] = 4;
        }
      }
      else {
        local_36[0] = 2;
        uVar6 = 0;
      }
      goto LAB_00445e74;
    }
    local_36[0] = 1;
  }
  uVar6 = 0;
  iVar8 = 0;
LAB_00445e74:
  if (local_36[0] == 0) {
    uVar7 = (uint)*(ushort *)(param_2 + 0x11);
    piVar2 = (int_u *)(iVar8 + uVar7 * 0x30);
    pbVar9 = pbVar11;
    if ((*piVar2 != 0) || (piVar2[2] == 0)) {
      for (; uVar7 <= uVar6; uVar7 = uVar7 + 1 & 0xffff) {
        piVar2 = (int_u *)(iVar8 + uVar7 * 0x30);
        if (*(char *)(piVar2 + 3) == '\n') {
          uVar10 = (uint)*pbVar9;
          local_30 = pbVar9 + 1;
          memcpy((void *)*piVar2,pbVar9 + 1,uVar10);
          *(undefined1 *)(*piVar2 + uVar10) = 0;
          pbVar9 = local_30 + uVar10;
        }
        else {
          iVar3 = FUN_004444b0((void *)*piVar2,pbVar9);
          pbVar9 = pbVar9 + iVar3;
        }
      }
    }
    iVar8 = iVar8 + (uint)*(ushort *)(param_2 + 0x11) * 0x30;
    if (*(int_u *)(iVar8 + 0x28) == 0) {
      local_184 = 0;
      local_188 = (uint)local_36[0] << 0x18;
      memcpy((void *)((int)&local_188 + 1),(void *)(param_2 + 0xf),4);
      protocol_sendcfg_receiver
                (auStack_5c,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
                 *(byte *)(param_2 + 9) & 0x1f);
      pbVar11 = (byte *)&local_188;
      uVar5 = 5;
    }
    else {
      local_3c = 0;
      memset(&local_188,0,300);
      local_38 = 0;
      local_188 = CONCAT13(local_36[0],local_188._1_3_);
      memcpy((void *)((int)&local_188 + 1),(void *)(param_2 + 0xf),4);
      local_3c = CONCAT22(0x127,local_3c._2_2_);
      local_44 = auStack_183;
      local_40 = &local_38;
      (**(code **)(iVar8 + 0x28))(pbVar11,local_44,local_40,local_3c);
      uVar6 = local_38 + 5;
      if (300 < uVar6) {
        uVar6 = 300;
      }
      local_38 = (ushort)uVar6;
      protocol_sendcfg_receiver
                (auStack_5c,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
                 *(byte *)(param_2 + 9) & 0x1f);
      pbVar11 = (byte *)&local_188;
      uVar5 = local_38;
    }
  }
  else {
    protocol_sendcfg_receiver
              (auStack_5c,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
               *(byte *)(param_2 + 9) & 0x1f);
    pbVar11 = local_36;
    uVar5 = 1;
  }
  protocol_send_v0(auStack_5c,0xf0,pbVar11,uVar5);
  return;
}


