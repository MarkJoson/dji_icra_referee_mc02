/* 00012070 _32 */

undefined4 _32(int param_1,int param_2,undefined4 *param_3)

{
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::rtc_reg_read:Invalid client \n");
    return 0xffffffff;
  }
  *param_3 = *(undefined4 *)(param_2 + -0x47f20000);
  return 0;
}


