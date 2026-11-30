/* 00430020 ntp_set_server_backup */

void ntp_set_server_backup(int param_1)

{
  if (param_1 != DAT_00492204) {
    DAT_0049220c = 1;
    DAT_00492204 = param_1;
  }
  return;
}


