/* 0043b244 protocol_get_ver_datalen */

void protocol_get_ver_datalen(undefined1 *param_1,int param_2)

{
  undefined1 uVar1;
  
  uVar1 = *(undefined1 *)(param_2 + 1);
  *param_1 = *(undefined1 *)(param_2 + 2);
  param_1[1] = uVar1;
  return;
}


