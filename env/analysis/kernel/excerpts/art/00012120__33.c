/* 00012120 _33 */

undefined4 _33(int param_1,int param_2,undefined4 param_3)

{
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::reg_write:Invalid client \n");
    return 0xffffffff;
  }
  *(undefined4 *)(param_2 + -0x47f20000) = param_3;
  return 0;
}


