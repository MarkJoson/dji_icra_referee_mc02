/* 00443d90 debug_log_init */

undefined4
debug_log_init(undefined1 param_1,undefined1 param_2,undefined1 param_3,char param_4,byte param_5,
              undefined4 param_6,undefined4 param_7)

{
  DAT_0048a5a0 = param_1;
  DAT_0048a5a3 = param_4 << 5 | param_5 & 0x1f;
  DAT_0048a5a1 = param_2;
  DAT_0048a5a4 = param_6;
  DAT_0048a5a2 = param_3;
  DAT_0048a5a8 = param_7;
  return 0;
}


