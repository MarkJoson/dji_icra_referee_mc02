/* 00012020 _19 */

undefined4 _19(int param_1,undefined4 *param_2,undefined4 param_3)

{
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::reg_write:Invalid client \n");
    return 0xffffffff;
  }
  *param_2 = param_3;
  return 0;
}


