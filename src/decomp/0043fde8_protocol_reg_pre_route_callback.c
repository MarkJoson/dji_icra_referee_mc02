extern void dbgv(const char*,unsigned);
/* 0043fde8 protocol_reg_pre_route_callback */

void protocol_reg_pre_route_callback(undefined4 param_1)

{
  dbgv("regpre",(unsigned)param_1);
  DAT_01893604 = param_1;
  return;
}


