/* 0043b8e4 protocol_sendcfg_ack_callback */
/* Renamed: param_1 -> cfg, param_2 -> ack_callback */

undefined4 protocol_sendcfg_ack_callback(int cfg,undefined4 ack_callback)

{
  *(undefined4 *)(cfg + 0x14) = ack_callback;
  return 0;
}


