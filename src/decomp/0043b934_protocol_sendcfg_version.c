/* 0043b934 protocol_sendcfg_version */

undefined4 protocol_sendcfg_version(undefined2 *param_1,short param_2)

{
  if (param_2 == 1) {
    *param_1 = 1;
  }
  else {
    *param_1 = 0;
  }
  return 0;
}


