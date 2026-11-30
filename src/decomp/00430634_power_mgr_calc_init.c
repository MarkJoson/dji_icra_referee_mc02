/* 00430634 power_mgr_calc_init */

void power_mgr_calc_init(short_u *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  unsigned char __pad16[16]; unsigned char __frame[6164];
#define local_40 (*( undefined4 * )( __frame + 0 ))
#define local_3c (*( undefined4 * )( __frame + 4 ))
#define local_38 (*( undefined4 * )( __frame + 8 ))
#define local_34 (*( undefined4 * )( __frame + 12 ))
#define local_30 (*( undefined4 * )( __frame + 16 ))
#define local_2c (*( undefined4 * )( __frame + 20 ))

  undefined1 auStack_28 [24];
  
  DAT_01897e6c = __floatsisf((int)param_1[1]);
  DAT_01897e6a = param_1[1];
  powerCalc = *param_1;
  iVar1 = 0;
  do {
    iVar2 = iVar1 + 1;
    (&DAT_01897e74)[iVar1] = *(undefined1 *)((int)param_1 + iVar1 + 8);
    iVar1 = iVar2;
  } while (iVar2 != 6);
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  uVar3 = __floatsisf((int)powerCalc);
  local_40 = HOST_ENDIAN_FLOAT(uVar3);
  uVar3 = __floatsisf((int)DAT_01897e6a);
  local_3c = HOST_ENDIAN_FLOAT(uVar3);
  protocol_sendcfg_receiver(auStack_28,0xf,0,0);
  protocol_sendcfg_attr(auStack_28,2,500,1,0);
  protocol_sendcfg_version(auStack_28,1);
  protocol_send(auStack_28,0x1804,&local_40,0x18);
  return;
}


