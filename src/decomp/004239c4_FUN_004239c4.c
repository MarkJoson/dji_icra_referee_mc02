/* 004239c4 FUN_004239c4 */

void FUN_004239c4(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined1 auStack_48 [24];
  undefined1 uStack_30;
  unsigned char __pad16[16]; unsigned char __frame[281];
#define local_2f (*( undefined1 * )( __frame + 0 ))
#define local_2e (*( undefined1 * )( __frame + 1 ))
#define local_2d (*( undefined1 * )( __frame + 2 ))
#define local_2c (*( undefined1 * )( __frame + 3 ))
#define local_2b (*( undefined1 * )( __frame + 4 ))
#define local_2a (*( undefined1 * )( __frame + 5 ))
#define local_29 (*( undefined4 * )( __frame + 6 ))
#define local_25 (*( uint * )( __frame + 10 ))
#define local_21 (*( undefined4 * )( __frame + 14 ))

  if (((DAT_0049163c < 3) ||
      (uVar3 = (uint)DAT_004893d1, uVar1 = GameState_GetLevel(), uVar3 != uVar1)) ||
     (uVar3 = (uint)DAT_004893d0, uVar1 = GameState_GetProgress(), uVar3 != uVar1)) {
    DAT_004893d1 = GameState_GetLevel();
    DAT_004893d0 = GameState_GetProgress();
    if ((DAT_004893d1 == 0) || (iVar2 = GameState_GetProgress(), iVar2 != 5)) {
      FUN_00422af4(2);
      FUN_00423904(2,DAT_004913c4);
    }
    else {
      FUN_00422af4(2);
      FUN_00423904(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8)
      ;
      local_2e = GameState_GetLevel();
      local_2f = 2;
      local_2d = 1;
      local_2c = 1;
      local_2b = 0x4b;
      local_2a = 0;
      local_29 = 0xdc000000;
      local_25 = (DAT_004913c4 >> 0x10 & 0xff) << 8 | (DAT_004913c4 >> 0x18) << 0x10 |
                 (DAT_004913c4 >> 8) << 0x18;
      local_21 = 0;
      protocol_sendcfg_receiver(auStack_48,5,0,0);
      protocol_sendcfg_version(auStack_48,1);
      protocol_sendcfg_attr(auStack_48,1,0,0,0);
      protocol_send(auStack_48,0x1160,&uStack_30,0x13);
    }
  }
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


