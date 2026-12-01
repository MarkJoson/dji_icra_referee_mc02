/* 00011d80 _29 */

undefined4 _29(int param_1,int param_2)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  
  if (param_1 == 0x40) {
    param_2 = param_2 + 4;
  }
  iVar3 = (&DAT_00013744)[param_2 * 0x27];
  if (iVar3 == -1) {
    pcVar2 = "DK::register_client:Device not found \n";
  }
  else {
    printk("DK::Regsitering client %d \n",iVar3);
    iVar1 = iVar3 * 0x9c;
    if ((&DAT_00013744)[iVar3 * 0x27] != -1) {
      if (*(int *)(&DAT_00013740 + iVar1) == 0) {
        _23(iVar1 + 0x13748);
        _23(iVar1 + 0x13758);
        *(undefined4 *)(&DAT_00013740 + iVar1) = 1;
        return (&DAT_00013744)[iVar3 * 0x27];
      }
      printk("DK::register_client:Client alreay in use \n");
      return 0xfffffff3;
    }
    pcVar2 = "DK::register_client:Invalid client \n";
  }
  printk(pcVar2);
  return 0xffffffed;
}


