/* 00011f50 _6 */

undefined4 _6(int param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::reg_write:Invalid client \n");
    uVar1 = 0xffffffff;
  }
  else {
    printk("DK::Reg write @ 0x%08lx : 0x%04x \n",(undefined4 *)(param_2 + -0x47f40000));
    *(undefined4 *)(param_2 + -0x47f40000) = param_3;
    uVar1 = 0;
  }
  return uVar1;
}


