/* 0042a6e8 set_forword_mode */

void set_forword_mode(byte param_1)

{
  DAT_004918b0 = param_1 & -(param_1 < 3);
  return;
}


