/* 0043b934 protocol_sendcfg_version */
/* Renamed: param_1 -> cfg, param_2 -> version */

undefined4 protocol_sendcfg_version(undefined2 *cfg,short version)

{
  if (version == 1) {
    *cfg = 1;
  }
  else {
    *cfg = 0;
  }
  return 0;
}


