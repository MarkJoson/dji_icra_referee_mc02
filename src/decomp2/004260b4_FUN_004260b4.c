/* 004260b4 FUN_004260b4 */

void FUN_004260b4(undefined4 param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  undefined1 uStack_30;
  undefined1 local_2f;
  undefined4 local_2e;
  byte local_10 [4];
  undefined4 local_c;
  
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


