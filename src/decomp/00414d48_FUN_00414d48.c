/* 00414d48 FUN_00414d48 */

void FUN_00414d48(undefined4 param_1,int param_2,undefined4 param_3,int_u *param_4)

{
  longlong lVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  char *pcVar8;
  unsigned char __pad16[16]; unsigned char __frame[65322];
#define local_30 (*( byte * )( __frame + 0 ))
#define local_2f (*( undefined1 * )( __frame + 1 ))
#define local_2e (*( undefined4 * )( __frame + 2 ))
#define local_2a (*( undefined4 * )( __frame + 6 ))
#define local_26 (*( undefined4 * )( __frame + 10 ))
#define local_22 (*( undefined4 * )( __frame + 14 ))
#define local_1e (*( undefined4 * )( __frame + 18 ))
#define local_1a (*( uint * )( __frame + 22 ))
#define local_16 (*( uint * )( __frame + 26 ))

  uVar3 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar3 < 3) {
    pcVar5 = &DAT_0048a8c0 + uVar3 * 0x6c;
    if (*pcVar5 == '\0') {
      *pcVar5 = '\x01';
      iVar4 = 0;
      do {
        iVar6 = (*(byte *)(param_2 + 9) & 0x1f) * 0x36 + iVar4;
        iVar4 = iVar4 + 1;
        *(undefined2 *)(&DAT_0048a8c0 + (iVar6 + 4) * 2) = *(undefined2 *)(param_2 + 10);
      } while (iVar4 != 0x32);
    }
    else {
      iVar4 = 0;
      pcVar8 = pcVar5;
      do {
        iVar4 = iVar4 + 2;
        if (*(short_u *)(pcVar8 + 8) == *(short_u *)(param_2 + 10)) {
          return;
        }
        pcVar8 = pcVar5 + iVar4;
      } while (iVar4 != 100);
      *(short_u *)(&DAT_0048a8c0 + (uVar3 * 0x36 + *(int_u *)(&DAT_0048a8c4 + uVar3 * 0x6c) + 4) * 2) =
           *(short_u *)(param_2 + 10);
      iVar4 = (*(byte *)(param_2 + 9) & 0x1f) * 0x6c;
      *(int_u *)(&DAT_0048a8c4 + iVar4) = *(int_u *)(&DAT_0048a8c4 + iVar4) + 1;
      iVar4 = (*(byte *)(param_2 + 9) & 0x1f) * 0x6c;
      if (0x31 < *(uint *)(&DAT_0048a8c4 + iVar4)) {
        *(undefined4 *)(&DAT_0048a8c4 + iVar4) = 0;
      }
    }
  }
  uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x10));
  *(undefined4 *)(param_2 + 0x10) = uVar2;
  uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x14));
  *(undefined4 *)(param_2 + 0x14) = uVar2;
  uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x18));
  *(undefined4 *)(param_2 + 0x18) = uVar2;
  uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x1c));
  *(undefined4 *)(param_2 + 0x1c) = uVar2;
  local_1e = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x20));
  *(undefined4 *)(param_2 + 0x20) = local_1e;
  local_2e = *(undefined4 *)(param_2 + 0x10);
  local_30 = *(byte *)(param_2 + 9) & 0x1f;
  local_2f = *(undefined1 *)(param_2 + 0xf);
  local_2a = *(undefined4 *)(param_2 + 0x14);
  local_26 = *(undefined4 *)(param_2 + 0x18);
  local_22 = *(undefined4 *)(param_2 + 0x1c);
  if (param_4 == (int_u *)0x0) {
    local_16 = 0;
    local_1a = 0;
  }
  else {
    lVar1 = (longlong)*param_4 * 1000000 + (longlong)param_4[1];
    uVar7 = (uint)lVar1;
    uVar3 = (uint)((ulonglong)lVar1 >> 0x20);
    local_1a = uVar7 * 0x1000000 | uVar7 >> 0x18 | (uVar7 & 0xff0000) >> 8 | (uVar7 & 0xff00) << 8;
    local_16 = uVar3 * 0x1000000 | uVar3 >> 0x18 | (uVar3 & 0xff0000) >> 8 | (uVar3 & 0xff00) << 8;
  }
  local_2e = HOST_ENDIAN_FLOAT();
  local_2a = HOST_ENDIAN_FLOAT(local_2a);
  local_26 = HOST_ENDIAN_FLOAT(local_26);
  local_22 = HOST_ENDIAN_FLOAT(local_22);
  local_1e = HOST_ENDIAN_FLOAT(local_1e);
  protocol_send_server(2,500,1,0,0x26,&local_30,0x1e);
  return;
}


