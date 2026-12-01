/* 000120cc _20 */

undefined4 _20(int param_1,undefined4 *param_2,undefined4 param_3,undefined4 *param_4)

{
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::cfg_read:Invalid client \n");
    return 0xffffffff;
  }
  *param_4 = *param_2;
  return 0;
}


