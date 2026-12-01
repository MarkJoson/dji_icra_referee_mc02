/* 00011fcc _18 */

undefined4 _18(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::rtc_reg_read:Invalid client \n");
    return 0xffffffff;
  }
  *param_3 = *param_2;
  return 0;
}


