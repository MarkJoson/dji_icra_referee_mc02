extern void dbgv(const char*,unsigned);
/* 0043fdf4 protocol_reg_post_route_callback */

void protocol_reg_post_route_callback(undefined4 param_1)

{
  dbgv("regpost",(unsigned)param_1);
  DAT_01893600 = param_1;
  return;
}


