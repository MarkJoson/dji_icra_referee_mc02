/* 004149d8 FUN_004149d8 */

void FUN_004149d8(undefined4 param_1,int param_2,undefined4 param_3,int_u *param_4)

{
  longlong lVar1;
  undefined4 uVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  uint uVar8;
  char *pcVar9;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define local_20 (*( uint * )( __frame + 0 ))
#define local_1c (*( undefined4 * )( __frame + 4 ))
#define local_18 (*( uint * )( __frame + 8 ))
#define local_14 (*( uint * )( __frame + 12 ))

  uVar4 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar4 < 10) {
    pcVar6 = &DAT_0048aa04 + uVar4 * 0x6c;
    if (*pcVar6 == '\0') {
      *pcVar6 = '\x01';
      iVar5 = 0;
      do {
        iVar7 = (*(byte *)(param_2 + 9) & 0x1f) * 0x36 + iVar5;
        iVar5 = iVar5 + 1;
        *(undefined2 *)(&DAT_0048aa04 + (iVar7 + 4) * 2) = *(undefined2 *)(param_2 + 10);
      } while (iVar5 != 0x32);
    }
    else {
      iVar5 = 0;
      pcVar9 = pcVar6;
      do {
        iVar5 = iVar5 + 2;
        if (*(short_u *)(pcVar9 + 8) == *(short_u *)(param_2 + 10)) {
          return;
        }
        pcVar9 = pcVar6 + iVar5;
      } while (iVar5 != 100);
      *(short_u *)(&DAT_0048aa04 + (uVar4 * 0x36 + *(int_u *)(&DAT_0048aa08 + uVar4 * 0x6c) + 4) * 2) =
           *(short_u *)(param_2 + 10);
      iVar5 = (*(byte *)(param_2 + 9) & 0x1f) * 0x6c;
      *(int_u *)(&DAT_0048aa08 + iVar5) = *(int_u *)(&DAT_0048aa08 + iVar5) + 1;
      iVar5 = (*(byte *)(param_2 + 9) & 0x1f) * 0x6c;
      if (0x31 < *(uint *)(&DAT_0048aa08 + iVar5)) {
        *(undefined4 *)(&DAT_0048aa08 + iVar5) = 0;
      }
    }
  }
  uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0xf));
  *(undefined4 *)(param_2 + 0xf) = uVar2;
  uVar2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x13));
  *(undefined4 *)(param_2 + 0x13) = uVar2;
  local_20 = CONCAT13(*(undefined1 *)(param_2 + 0x17),
                      (int3)CONCAT31(local_20._0_3_,*(undefined1 *)(param_2 + 9))) & 0x3ffff1f;
  uVar4 = __fixunssfsi(uVar2);
  local_20 = local_20 & 0xff0000ff | (uVar4 & 0xffff) << 8;
  local_1c = *(undefined4 *)(param_2 + 0xf);
  if (param_4 == (int_u *)0x0) {
    local_14 = 0;
    local_18 = 0;
  }
  else {
    lVar1 = (longlong)*param_4 * 1000000 + (longlong)param_4[1];
    uVar8 = (uint)lVar1;
    uVar4 = (uint)((ulonglong)lVar1 >> 0x20);
    local_18 = uVar8 * 0x1000000 | uVar8 >> 0x18 | (uVar8 & 0xff0000) >> 8 | (uVar8 & 0xff00) << 8;
    local_14 = uVar4 * 0x1000000 | uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8;
  }
  local_1c = HOST_ENDIAN_FLOAT();
  local_20 = local_20 & 0xff0000ff |
             ((local_20 >> 8 & 0xffff) >> 8 | (local_20 >> 8 & 0xff) << 8) << 8;
  protocol_send_server(2,500,1,0,0x25,&local_20,0x10);
  bVar3 = *(byte *)(param_2 + 0x17) & 3;
  if (bVar3 == 2) {
    GameState_SetLightEffectBits(0x200000);
    stimer_set_period_ms(DAT_0048ae7c,300);
    uVar2 = DAT_0048ae7c;
  }
  else {
    if (bVar3 != 1) {
      return;
    }
    GameState_SetLightEffectBits(0x100000);
    stimer_set_period_ms(DAT_0048ae78,300);
    uVar2 = DAT_0048ae78;
  }
  stimer_reset(uVar2);
  return;
}


