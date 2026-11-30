/* 00437770 atcah_include_data */

void atcah_include_data(int_u *param_1)

{
  int iVar1;
  undefined1 *puVar2;
  void *__s;
  
  __s = (void *)*param_1;
  if ((*(byte *)(param_1 + 3) & 0x10) == 0) {
    if ((*(byte *)(param_1 + 3) & 0x20) == 0) {
      memset(__s,0,8);
    }
    else {
      memcpy(__s,(void *)param_1[1],8);
    }
    iVar1 = *param_1;
    *param_1 = iVar1 + 8;
    *(undefined1 *)(iVar1 + 8) = 0;
    *(undefined1 *)(iVar1 + 9) = 0;
    *(undefined1 *)(iVar1 + 10) = 0;
    iVar1 = *param_1 + 3;
  }
  else {
    memcpy(__s,(void *)param_1[1],0xb);
    iVar1 = *param_1 + 0xb;
  }
  *param_1 = iVar1;
  puVar2 = (undefined1 *)*param_1;
  *param_1 = (int)(puVar2 + 1);
  *puVar2 = *(undefined1 *)(param_1[2] + 8);
  puVar2 = (undefined1 *)*param_1;
  if ((*(byte *)(param_1 + 3) & 0x40) == 0) {
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
  }
  else {
    memcpy(puVar2,(void *)(param_1[2] + 4),4);
  }
  iVar1 = *param_1;
  *param_1 = iVar1 + 5;
  *(undefined1 *)(iVar1 + 4) = *(undefined1 *)param_1[2];
  puVar2 = (undefined1 *)*param_1;
  *param_1 = (int)(puVar2 + 1);
  *puVar2 = *(undefined1 *)(param_1[2] + 1);
  puVar2 = (undefined1 *)*param_1;
  if ((*(byte *)(param_1 + 3) & 0x40) == 0) {
    *puVar2 = 0;
    puVar2[1] = 0;
  }
  else {
    iVar1 = param_1[2];
    *puVar2 = *(undefined1 *)(iVar1 + 2);
    puVar2[1] = *(undefined1 *)(iVar1 + 3);
  }
  *param_1 = *param_1 + 2;
  return;
}


