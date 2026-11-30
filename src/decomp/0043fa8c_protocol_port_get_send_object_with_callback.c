extern void dbgv(const char*,unsigned);
/* 0043fa8c protocol_port_get_send_object_with_callback */

undefined4
protocol_port_get_send_object_with_callback
          (uint param_1,undefined4 param_2,undefined2 param_3,undefined4 param_4,undefined4 param_5)

{
  uint local_res0;
  undefined4 local_res4;
  undefined2 uStack_26;
  undefined1 *in_stack_ffffffdc;
  unsigned char __pad16[16]; unsigned char __frame[24];
#define local_20 (*( undefined4 * )( __frame + 0 ))
#define local_18 (*( undefined1 (*)[8] )( __frame + 8 ))

  local_18[0] = 1;
  local_res0 = param_1;
  local_res4 = param_2;
  if (DAT_01893604 != (code *)0x0) {
    dbgv("pre_cb",(unsigned)DAT_01893604); dbgv("pre_res0",local_res0);
    local_20 = CONCAT22(param_3,local_20._2_2_);
    (*DAT_01893604)(uStack_26,&local_res0,local_20,local_18);
    in_stack_ffffffdc = (undefined1 *)register0x00000074;
  }
  protocol_port_get_send_object(local_res0,param_4,param_5,local_18[0]);
  if (DAT_01893600 != (code *)0x0) {
    dbgv("post_cb",(unsigned)DAT_01893600); dbgv("post_res0",local_res0);
    (*DAT_01893600)(local_res0 >> 0x10,CONCAT22(param_3,(short)in_stack_ffffffdc),param_5);
  }
  return 0;
}


