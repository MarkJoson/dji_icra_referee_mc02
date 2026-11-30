/* 0042e2d8 armor_get_cfg_handler */

void armor_get_cfg_handler(undefined4 param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = *(byte *)(param_2 + 9) & 0x1f;
  iVar1 = RobotCfgTab_GetArmorCfg();
  if ((uVar2 < 10) &&
     (iVar1 = memcmp((void *)(iVar1 + uVar2 * 0xc),(void *)(param_2 + 0xf),0xc), iVar1 != 0)) {
    FUN_0042de30((uint)*(ushort *)(param_2 + 8) << 0x10);
    return;
  }
  return;
}


