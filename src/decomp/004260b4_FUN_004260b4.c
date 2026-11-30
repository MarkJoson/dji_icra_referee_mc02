/* 004260b4 FUN_004260b4 */

void FUN_004260b4(undefined4 param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  undefined1 uStack_30;
  unsigned char __pad16[16]; unsigned char __frame[51];
#define local_2f (*( undefined1 * )( __frame + 0 ))
#define local_2e (*( undefined4 * )( __frame + 1 ))
#define local_10 (*( byte (*)[4] )( __frame + 31 ))
#define local_c (*( undefined4 * )( __frame + 35 ))

  bVar2 = *(byte *)(param_2 + 9) & 0x1f;
  if (bVar2 < 3) {
    local_2f = *(undefined1 *)(param_2 + 0xf);
    local_2e = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x10));
    iVar1 = Shooter_DetectShoot(bVar2,&uStack_30);
    if ((iVar1 != 0) && (iVar1 = RobotState_GetWorkMode(), iVar1 != 2)) {
      local_10[0] = bVar2;
      local_c = Shooter_GetHurtPercent(bVar2);
      event_publish(&DAT_004916a0,local_10,8);
    }
  }
  return;
}


