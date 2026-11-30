/* 004343d0 atcab_genkey_base */

int atcab_genkey_base(undefined1 param_1,undefined2 param_2,byte *param_3,void *param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uStack_a0;
  undefined1 local_9f;
  undefined1 local_9d;
  undefined2 local_9c;
  byte local_9a;
  byte local_99;
  byte local_98;
  ushort local_16;
  
  if (param_3 != (byte *)0x0) {
    local_9a = *param_3;
    local_99 = param_3[1];
    local_98 = param_3[2];
  }
  local_9d = param_1;
  local_9c = param_2;
  iVar1 = atGenKey(&uStack_a0);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(6);
    iVar1 = atwake();
    if ((iVar1 == 0) && (iVar1 = atsend(&uStack_a0,local_9f), iVar1 == 0)) {
      atca_delay_ms(uVar2);
      iVar1 = atreceive(&local_9a,local_16);
      if (iVar1 == 0) {
        if (local_16 < 4) {
          iVar1 = (local_16 == 0) + 0xe6;
        }
        else {
          iVar1 = isATCAError(&local_9a);
          if (((iVar1 == 0) && (param_4 != (void *)0x0)) && (4 < local_9a)) {
            memcpy(param_4,&local_99,local_9a - 3);
          }
        }
      }
    }
  }
  atidle();
  return iVar1;
}


