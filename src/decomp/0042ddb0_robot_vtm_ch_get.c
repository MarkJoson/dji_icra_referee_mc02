/* 0042ddb0 robot_vtm_ch_get */

undefined1 robot_vtm_ch_get(uint channel,uint index)

{
  undefined1 value;
  undefined *channel_tab;
  
  index = index & 0xff;
  if ((channel & 0xff) < 3) {
    channel_tab = (&p_robot_vtm_channel_map)[channel & 0xff];
  }
  else {
    channel_tab = &g_robot_vtm_tab_ch1;
  }
  if (index < 0xb) {
    value = channel_tab[index];
  }
  else {
    value = 0;
    if (index - 0x65 < 10) {
      return channel_tab[index - 0x5a];
    }
  }
  return value;
}


