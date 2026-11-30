/* 00425c1c light_manager_offline */

void light_manager_offline(byte param_1)

{
  if (param_1 < 2) {
    DAT_00491619 = 0;
    DAT_0049161b = 0;
    DAT_00491618 = 1;
    DAT_0049161a = 1;
    return;
  }
  if (param_1 == 2) {
    DAT_0049161c._1_1_ = 0;
    DAT_0049161c._0_1_ = 1;
    return;
  }
  return;
}


