/* 0042e2d8 armor_get_cfg_handler */

void armor_get_cfg_handler(undefined4 unused,int pkt)

{
  int armor_cfg_base;
  uint cfg_index;
  
  cfg_index = *(byte *)(pkt + 9) & 0x1f;
  armor_cfg_base = RobotCfgTab_GetArmorCfg();
  if ((cfg_index < 10) &&
     (armor_cfg_base = memcmp((void *)(armor_cfg_base + cfg_index * 0xc),(void *)(pkt + 0xf),0xc), armor_cfg_base != 0)) {
    armor_send_cfg((uint)*(ushort *)(pkt + 8) << 0x10);
    return;
  }
  return;
}


