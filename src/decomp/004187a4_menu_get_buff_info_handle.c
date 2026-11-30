/* 004187a4 menu_get_buff_info_handle */

void menu_get_buff_info_handle(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined1 *__format;
  int param3;
  char acStack_38 [15];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_29 (*( undefined1 * )( __frame + 0 ))
  iVar1 = snprintf(&DAT_0048b268,0x80,REAL_TIME_PAGE_BUFF_INFO_FMT,(uint)*(byte *)(param_2 + 0xf),
                   &DAT_00446940);
  param3 = 0;
  if (*(char *)(param_2 + 0xf) == '\0') {
    __format = REAL_TIME_PAGE_BUFF_INFO_NONE;
  }
  else {
    while (param3 < (int)(uint)*(byte *)(param_2 + 0xf)) {
      memcpy(acStack_38,(void *)(param_2 + param3 * 0x10 + 0x10),0x10);
      param3 = param3 + 1;
      local_29 = 0;
      iVar2 = snprintf(&DAT_0048b268 + iVar1,0x80 - iVar1,"%d.%s ",param3,acStack_38);
      if ((iVar2 < 0) || (iVar1 = iVar1 + iVar2, 0x7f < iVar1)) break;
    }
    if (0x7f < iVar1) {
      DAT_0048b2e8 = 1;
      return;
    }
    __format = "   ";
  }
  snprintf(&DAT_0048b268 + iVar1,0x80 - iVar1,__format);
  DAT_0048b2e8 = 1;
  return;
}


