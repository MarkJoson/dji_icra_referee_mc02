/* 00011ef4 _5 */

undefined4 _5(int param_1,int param_2,undefined4 *param_3)

{
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::reg_read:Invalid client \n");
    return 0xffffffff;
  }
  *param_3 = *(undefined4 *)(param_2 + -0x47f40000);
  return 0;
}


