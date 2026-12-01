/* 00011e58 _38 */

void _38(int param_1)

{
  int iVar1;
  char *pcVar2;
  
  printk("DK::Unregsitering client %d \n",param_1);
  iVar1 = param_1 * 0x9c;
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    pcVar2 = "DK::unregister_client:Invalid client \n";
  }
  else {
    if (*(int *)(&DAT_00013740 + iVar1) != 0) {
      _9(iVar1 + 0x13748);
      _9(iVar1 + 0x13758);
      *(undefined4 *)(&DAT_00013740 + iVar1) = 0;
      return;
    }
    pcVar2 = "DK::unregister_client:Client not registered \n";
  }
  printk(pcVar2);
  return;
}


