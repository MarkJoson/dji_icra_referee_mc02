/* 0042de30 armor_send_cfg (was FUN_0042de30) */
#define k_armor_cfg_block_len 0xc
#define k_armor_cmd_send_cfg 0x1017
void armor_send_cfg(uint cfg_word) __asm__("FUN_0042de30");
void armor_send_cfg(uint cfg_word)

{
  /* cfg_word packs the armor cfg index (bits 16-20), receiver id (bits 21-23)
     and module id (bits 24+); armor_cfg_base is the 12-byte-per-entry table. */
  int armor_cfg_base;
  uint cfg_index;
  undefined1 receiver_id;
  undefined1 cfg [28];
  
  cfg_index = cfg_word >> 0x10 & 0x1f;
  armor_cfg_base = RobotCfgTab_GetArmorCfg();
  if (cfg_index < 0xb) {
    receiver_id = (undefined1)(cfg_word >> 0x18);
    protocol_sendcfg_receiver(cfg,receiver_id,cfg_word >> 0x15 & 7,cfg_index);
    protocol_sendcfg_version(cfg,1);
    protocol_sendcfg_attr(cfg,2,500,1,0);
    protocol_send(cfg,k_armor_cmd_send_cfg,armor_cfg_base + cfg_index * k_armor_cfg_block_len,k_armor_cfg_block_len);
  }
  return;
}


