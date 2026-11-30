/* 0043be2c protocol_send_v0 */
/* Renamed: param_1 -> cfg, param_2 -> cmd_id */

void protocol_send_v0(undefined2 *cfg,undefined2 cmd_id)

{
  *cfg = 0;
  protocol_send(cfg,cmd_id);
  *cfg = 1;
  return;
}


