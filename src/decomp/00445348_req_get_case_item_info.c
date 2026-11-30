/* 00445348 req_get_case_item_info */

void req_get_case_item_info(undefined4 param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  size_t sVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  uint uVar6;
  byte *pbVar7;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  size_t sVar12;
  undefined8 uVar13;
  unsigned char __pad16[16]; unsigned char __frame[332];
#define local_a0 (*( byte (*)[4] )( __frame + 0 ))
#define local_9c (*( undefined1 * )( __frame + 4 ))
#define local_9b (*( undefined1 * )( __frame + 5 ))
#define local_9a (*( undefined1 * )( __frame + 6 ))
#define local_99 (*( undefined1 * )( __frame + 7 ))
#define local_98 (*( undefined1 * )( __frame + 8 ))
#define local_48 (*( undefined8 * )( __frame + 88 ))
#define local_30 (*( undefined8 * )( __frame + 112 ))

  undefined1 auStack_97 [4];
  undefined1 auStack_93 [75];

  memset(local_a0,0,0x51);
  uVar6 = (uint)*(ushort *)(param_2 + 0x11);
  uVar8 = (uint)*(ushort *)(param_2 + 0xf);
  bVar1 = 1;
  if (0x1d < uVar8) {
LAB_00445478:
    local_a0[0] = bVar1;
    iVar2 = 1;
    goto LAB_00445480;
  }
  bVar1 = 1;
  if ((&DAT_0189799c)[uVar8 * 0x10] != '\x01') goto LAB_00445478;
  iVar2 = (&DAT_01897994)[uVar8 * 4];
  iVar9 = *(int_u *)(iVar2 + 4);
  bVar1 = 2;
  if ((*(ushort *)(iVar2 + 0x14) <= uVar6) ||
     (bVar1 = 2,
     ((int)(uint)*(byte *)(*(int_u *)(iVar2 + 0xc) + (uint)(*(ushort *)(param_2 + 0x11) >> 3)) >>
      (uVar6 & 7) & 1U) == 0)) goto LAB_00445478;
  uVar8 = *(ushort *)(param_2 + 0x13) + uVar6 & 0xffff;
  if (*(ushort *)(iVar2 + 0x14) <= uVar8) {
    bVar1 = 3;
    goto LAB_00445478;
  }
  if (*(ushort *)(param_2 + 0x13) != 0) {
    iVar2 = strcmp(*(char **)(iVar9 + uVar6 * 0x30 + 4),*(char **)(iVar9 + uVar8 * 0x30 + 4));
    bVar1 = 3;
    if (iVar2 != 0) goto LAB_00445478;
  }
  iVar9 = iVar9 + uVar8 * 0x30;
  sVar12 = 0;
  if (*(char **)(iVar9 + 8) != (char *)0x0) {
    sVar12 = strlen(*(char **)(iVar9 + 8));
    sVar12 = sVar12 & 0xff;
  }
  if (*(char **)(iVar9 + 0x24) == (char *)0x0) {
    sVar3 = 0;
  }
  else {
    sVar3 = strlen(*(char **)(iVar9 + 0x24));
    sVar3 = sVar3 & 0xff;
  }
  local_a0[1] = *(byte *)(iVar9 + 0xc);
  local_a0[3] = *(undefined1 *)(iVar9 + 0x20);
  local_a0[2] = (byte)sVar12;
  local_9c = (undefined1)sVar3;
  uVar11 = *(undefined4 *)(iVar9 + 0x1c);
  uVar10 = *(undefined4 *)(iVar9 + 0x18);
  uVar13 = *(undefined8 *)(iVar9 + 0x18);
  switch((uint)local_a0[1]) {
  case 0:
  case 10:
    local_9b = __fixunsdfsi();
    local_9a = __fixunsdfsi(uVar10,uVar11);
    goto LAB_004455f8;
  case 1:
    uVar4 = __fixunsdfsi();
    local_30._0_4_ = CONCAT22(uVar4,local_30._2_2_);
    uVar5 = __fixunsdfsi(uVar10,uVar11);
    goto LAB_0044562c;
  case 2:
    local_30._0_4_ = __fixunsdfsi();
    local_48._0_4_ = __fixunsdfsi(uVar10,uVar11);
    goto LAB_00445664;
  case 3:
    local_30 = __fixunsdfdi();
    uVar13 = __fixunsdfdi(uVar10,uVar11);
    break;
  case 4:
    local_9b = __fixdfsi();
    local_9a = __fixdfsi(uVar10,uVar11);
LAB_004455f8:
    iVar2 = 2;
LAB_0044575c:
    iVar2 = iVar2 + 5;
    goto LAB_00445760;
  case 5:
    uVar4 = __fixdfsi();
    local_30._0_4_ = CONCAT22(uVar4,local_30._2_2_);
    uVar5 = __fixdfsi(uVar10,uVar11);
LAB_0044562c:
    local_9b = (undefined1)((ushort)uVar4 >> 8);
    local_9a = (undefined1)uVar4;
    local_48._0_4_ = CONCAT22(uVar5,local_48._2_2_);
    local_99 = (undefined1)((ushort)uVar5 >> 8);
    local_98 = (undefined1)uVar5;
    iVar2 = 4;
    goto LAB_0044575c;
  case 6:
    local_30._0_4_ = __fixdfsi();
    local_48._0_4_ = __fixdfsi(uVar10,uVar11);
LAB_00445664:
    memcpy(&local_9b,&local_30,4);
    memcpy(auStack_97,&local_48,4);
    iVar2 = 0xd;
    goto LAB_00445760;
  case 7:
    local_30 = __fixdfdi();
    uVar13 = __fixdfdi(uVar10,uVar11);
    break;
  case 8:
    iVar2 = local_a0[1] + 5;
    local_30._0_4_ = __truncdfsf2();
    local_48._0_4_ = __truncdfsf2(uVar10,uVar11);
    memcpy(&local_9b,&local_30,4);
    memcpy(auStack_97,&local_48,4);
    goto LAB_00445760;
  case 9:
    local_30 = *(undefined8 *)(iVar9 + 0x10);
    break;
  default:
    iVar2 = 0;
    goto LAB_0044575c;
  }
  local_48 = uVar13;
  memcpy(&local_9b,&local_30,8);
  memcpy(auStack_93,&local_48,8);
  iVar2 = 0x15;
LAB_00445760:
  if (sVar12 != 0) {
    pbVar7 = local_a0 + iVar2;
    iVar2 = iVar2 + sVar12;
    memcpy(pbVar7,*(void **)(iVar9 + 8),sVar12);
  }
  if (sVar3 != 0) {
    pbVar7 = local_a0 + iVar2;
    iVar2 = iVar2 + sVar3;
    memcpy(pbVar7,*(void **)(iVar9 + 0x24),sVar3);
  }
LAB_00445480:
  protocol_sendcfg_receiver
            (&local_48,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
             *(byte *)(param_2 + 9) & 0x1f);
  protocol_send_v0(&local_48,0xe4,local_a0,iVar2);
  return;
}


