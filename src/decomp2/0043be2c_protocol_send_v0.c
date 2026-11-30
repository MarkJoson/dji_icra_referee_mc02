/* 0043be2c protocol_send_v0 */

void protocol_send_v0(undefined2 *param_1,undefined2 param_2)

{
  *param_1 = 0;
  protocol_send(param_1,param_2);
  *param_1 = 1;
  return;
}


