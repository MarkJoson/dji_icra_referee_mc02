/* 00425384 FUN_00425384 */

void FUN_00425384(uint param_1,undefined4 param_2,uint param_3)

{
  undefined4 uVar1;
  undefined1 auStack_40 [24];
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_26;
  undefined1 local_25;
  undefined1 local_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_21;
  uint local_20;
  uint local_1c;
  
  local_27 = 1;
  local_26 = 1;
  local_28 = 0xfe;
  local_25 = 0;
  uVar1 = __floatsisf(param_2);
  uVar1 = __divsf3(uVar1,DAT_00449868);
  uVar1 = __mulsf3(uVar1,DAT_004498d8);
  local_24 = __fixunssfsi(uVar1);
  local_23 = 2;
  local_20 = param_3 << 0x18 | param_3 >> 0x18 | (param_3 & 0xff0000) >> 8 | (param_3 & 0xff00) << 8
  ;
  local_1c = (param_1 >> 0x10 & 0xff) << 8 | (param_1 >> 0x18) << 0x10 | (param_1 >> 8) << 0x18;
  local_22 = 1;
  local_21 = 0;
  protocol_sendcfg_receiver(auStack_40,5,0,0);
  protocol_sendcfg_version(auStack_40,1);
  protocol_sendcfg_attr(auStack_40,1,0,0,0);
  protocol_send(auStack_40,0x1157,&local_28,0x10);
  return;
}


