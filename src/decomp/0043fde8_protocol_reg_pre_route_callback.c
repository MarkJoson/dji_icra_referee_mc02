extern void dbgv(const char*,unsigned);
/* 0043fde8 protocol_reg_pre_route_callback */
/* Renamed: param_1 -> callback */

void protocol_reg_pre_route_callback(undefined4 callback)

{
  dbgv("regpre",(unsigned)callback);
  p_protocol_pre_route_cb = callback;
  return;
}


