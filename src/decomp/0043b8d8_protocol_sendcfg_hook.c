/* 0043b8d8 protocol_sendcfg_hook */
/* Renamed: param_1 -> cfg, param_2 -> hook */

undefined4 protocol_sendcfg_hook(int cfg,undefined4 hook)

{
  *(undefined4 *)(cfg + 0x10) = hook;
  return 0;
}


