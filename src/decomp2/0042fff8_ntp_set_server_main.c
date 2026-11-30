/* 0042fff8 ntp_set_server_main */

void ntp_set_server_main(int param_1)

{
  if (param_1 != DAT_00492208) {
    DAT_0049220c = 1;
    DAT_00492208 = param_1;
  }
  return;
}


