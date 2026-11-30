extern void dbgv(const char*,unsigned);
/* 0043fdf4 protocol_reg_post_route_callback */
/* Renamed: param_1 -> callback */

void protocol_reg_post_route_callback(undefined4 callback)

{
  dbgv("regpost",(unsigned)callback);
  p_protocol_post_route_cb = callback;
  return;
}


