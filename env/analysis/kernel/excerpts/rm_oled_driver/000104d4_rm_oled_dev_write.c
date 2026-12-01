/* 000104d4 rm_oled_dev_write */

uint rm_oled_dev_write(undefined4 param_1,char *param_2,uint param_3)

{
  uint uVar1;
  int unaff_gp;
  
  memset(&DAT_000111f4,0,0x400);
  if (param_3 < 0x401) {
    if ((param_3 == 1) && (*param_2 == 'U')) {
      FUN_000102f4();
      OLED_Clear(1);
      OLED_RefreshGram();
      printk("write count is %d,*buf is 0x%x+++++++++++++\n",1,(int)*param_2);
      return 1;
    }
  }
  else {
    param_3 = 0x400;
  }
  uVar1 = param_3;
  if (((param_3 | (uint)param_2 | (uint)(param_2 + param_3)) & *(uint *)(unaff_gp + 0x18)) == 0) {
    __copy_user(&DAT_000111f4,param_2);
  }
  if (uVar1 == 0) {
    OLED_RefreshGram();
  }
  else {
    param_3 = 0xffffffff;
  }
  return param_3;
}


