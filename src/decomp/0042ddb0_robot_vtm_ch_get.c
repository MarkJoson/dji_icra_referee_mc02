/* 0042ddb0 robot_vtm_ch_get */

undefined1 robot_vtm_ch_get(uint param_1,uint param_2)

{
  undefined1 uVar1;
  undefined *puVar2;
  
  param_2 = param_2 & 0xff;
  if ((param_1 & 0xff) < 3) {
    puVar2 = (&PTR_DAT_0044acd8)[param_1 & 0xff];
  }
  else {
    puVar2 = &DAT_00491e7d;
  }
  if (param_2 < 0xb) {
    uVar1 = puVar2[param_2];
  }
  else {
    uVar1 = 0;
    if (param_2 - 0x65 < 10) {
      return puVar2[param_2 - 0x5a];
    }
  }
  return uVar1;
}


