/* 0043b760 protocol_local_init */

undefined4
protocol_local_init(undefined1 param_1,undefined1 param_2,undefined1 param_3,char param_4,
                   byte param_5)

{
  DAT_00492ea4 = param_1;
  DAT_00492ea5 = param_2;
  DAT_00492ea0._0_1_ = param_3;
  DAT_00492ea0._1_1_ = param_4 << 5 | param_5 & 0x1f;
  return 0;
}


