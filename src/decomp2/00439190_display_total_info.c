/* 00439190 display_total_info */

void display_total_info(char param_1,uint param_2,char *param_3,int param_4,byte param_5)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  char acStack_30 [20];
  
  uVar3 = (uint)param_5;
  if ((debug_flag == param_1) || (param_1 == '\0')) {
    sprintf(&DAT_00492b60,"atca_status=%02x ",param_2 & 0xff);
    if (param_3 != (char *)0x0) {
      strncat(&DAT_00492b60,param_3,0x1ff);
    }
    if ((param_4 != 0) && (uVar3 != 0)) {
      iVar2 = 0;
      bVar1 = uVar3 != 0;
      while (bVar1) {
        sprintf(acStack_30,"%02x ",(uint)*(byte *)(param_4 + iVar2));
        iVar2 = iVar2 + 1;
        strcat(&DAT_00492b60,acStack_30);
        bVar1 = iVar2 < (int)uVar3;
      }
    }
    strcat(&DAT_00492b60,"\r\n");
    printf(&DAT_00492b60);
  }
  return;
}


