/* 004450dc req_get_group_info */

void req_get_group_info(undefined4 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  size_t sVar3;
  undefined1 uVar5;
  uint uVar4;
  uint uVar6;
  ushort uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  char *__s;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define local_98 (*( undefined4 * )( __frame + 0 ))
#define local_94 (*( short_u * )( __frame + 4 ))

  undefined1 auStack_92 [102];
  undefined1 auStack_2c [32];
  
  memset(&local_98,0,0x6a);
  uVar1 = (uint)*(ushort *)(param_2 + 0xf);
  if ((uVar1 < 0x1e) && ((&DAT_0189799c)[uVar1 * 0x10] == '\x01')) {
    if (*(char *)(param_2 + 0x11) == '\0') {
      uVar7 = (&DAT_0189799a)[uVar1 * 8];
    }
    else {
      uVar7 = (&DAT_01897998)[uVar1 * 8];
    }
    uVar5 = 2;
    if (*(ushort *)(param_2 + 0x12) < uVar7) goto LAB_0044517c;
  }
  else {
    uVar5 = 1;
  }
  local_98 = CONCAT13(uVar5,local_98._1_3_);
LAB_0044517c:
  iVar10 = 1;
  if (local_98._0_1_ == '\0') {
    iVar2 = (&DAT_01897994)[uVar1 * 4];
    iVar10 = *(int_u *)(iVar2 + 0x10);
    uVar7 = *(ushort *)(iVar2 + 0x16);
    if (*(char *)(param_2 + 0x11) != '\0') {
      iVar10 = *(int_u *)(iVar2 + 0xc);
      uVar7 = *(ushort *)(iVar2 + 0x14);
    }
    uVar9 = (uVar7 >> 3) + 1 & 0xff;
    uVar1 = 0;
    for (uVar6 = 0; uVar8 = uVar6 & 0xff, uVar8 < uVar9; uVar6 = uVar6 + 1) {
      uVar4 = 0;
      do {
        if (((int)(uint)*(byte *)(iVar10 + uVar6) >> (uVar4 & 0x1f) & 1U) != 0) {
          if (uVar1 == *(ushort *)(param_2 + 0x12)) {
            local_98 = local_98 & 0xff0000ff | ((uVar6 & 0x1fff) * 8 + uVar4 & 0xffff) << 8;
          }
          else if (uVar1 == *(ushort *)(param_2 + 0x12) + 1) {
            local_94 = (((ushort)uVar4 & 0xff) - (short)(local_98 >> 8)) + (short)uVar8 * 8;
            goto LAB_00445298;
          }
          uVar1 = uVar1 + 1 & 0xff;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 != 8);
    }
LAB_00445298:
    if (uVar8 == uVar9) {
      local_94 = uVar7 - (short)(local_98 >> 8);
    }
    uVar1 = local_98 >> 8 & 0xffff;
    if (*(char *)(param_2 + 0x11) == '\0') {
      __s = *(char **)(*(int_u *)(iVar2 + 8) + uVar1 * 0x10 + 4);
    }
    else {
      __s = *(char **)(*(int_u *)(iVar2 + 4) + uVar1 * 0x30 + 4);
    }
    sVar3 = strlen(__s);
    local_98 = CONCAT31(local_98._0_3_,(char)sVar3);
    memcpy(auStack_92,__s,sVar3 & 0xff);
    iVar10 = (local_98 & 0xff) + 6;
  }
  protocol_sendcfg_receiver
            (auStack_2c,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(auStack_2c,0xe6,&local_98,iVar10);
  return;
}


