/* 0043b8cc protocol_sendcfg_callback */
/* Renamed: param_1 -> cfg, param_2 -> callback */

undefined4 protocol_sendcfg_callback(int cfg,undefined4 callback)

{
  *(undefined4 *)(cfg + 0xc) = callback;
  return 0;
}


