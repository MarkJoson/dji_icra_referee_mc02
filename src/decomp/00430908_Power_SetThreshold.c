/* 00430908 Power_SetThreshold */

void Power_SetThreshold(short param_1)

{
  undefined4 uVar1;
  unsigned char __pad16[16]; unsigned char __frame[6164];
#define local_40 (*( undefined4 * )( __frame + 0 ))
#define local_3c (*( undefined4 * )( __frame + 4 ))
#define local_38 (*( undefined4 * )( __frame + 8 ))
#define local_34 (*( undefined4 * )( __frame + 12 ))
#define local_30 (*( undefined4 * )( __frame + 16 ))
#define local_2c (*( undefined4 * )( __frame + 20 ))

  undefined1 auStack_28 [28];
  
  powerCalc = param_1;
  uVar1 = __floatsisf();
  local_40 = uVar1;
  local_3c = __floatsisf((int)DAT_01897e6a);
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  local_40 = HOST_ENDIAN_FLOAT(uVar1);
  local_3c = HOST_ENDIAN_FLOAT(local_3c);
  if (-1 < powerCalc) {
    protocol_sendcfg_receiver(auStack_28,0xf,0,0);
    protocol_sendcfg_attr(auStack_28,2,500,1,2);
    protocol_sendcfg_version(auStack_28,1);
    protocol_send(auStack_28,0x1804,&local_40,0x18);
  }
  return;
}


