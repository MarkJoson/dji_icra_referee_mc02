/* 00425ca0 FUN_00425ca0 */

void FUN_00425ca0(undefined1 param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  uint *puVar3;
  char cVar5;
  uint uVar4;
  undefined1 auStack_38 [24];
  unsigned char __pad16[16]; unsigned char __frame[5929];
#define local_20 (*( undefined1 (*)[3] )( __frame + 0 ))
#define local_1d (*( undefined4 * )( __frame + 3 ))
#define local_19 (*( undefined4 * )( __frame + 7 ))
#define local_15 (*( undefined4 * )( __frame + 11 ))
#define local_c (*( undefined1 * )( __frame + 20 ))
#define local_b (*( byte * )( __frame + 21 ))
#define local_a (*( undefined1 * )( __frame + 22 ))

  undefined1 auStack_11 [5];

  cVar5 = sysparam_get_robotid();
  local_a = 0xe;
  local_b = cVar5 - 1;
  local_c = param_1;
  if ((6 < local_b) && (local_b = cVar5 + 0xa2, 6 < (byte)(cVar5 + 0x9bU))) {
    local_c = 3;
    local_b = 0;
  }
  protocol_sendcfg_receiver(auStack_38,0xe,0,0);
  protocol_send_v0(auStack_38,0x1705,&local_c,3);
  local_20[0] = param_1;
  local_1d = HOST_ENDIAN_FLOAT(0);
  local_19 = HOST_ENDIAN_FLOAT(DAT_0044995c);
  local_15 = HOST_ENDIAN_FLOAT(0);
  uVar4 = HOST_ENDIAN_FLOAT(DAT_00449960);
  uVar2 = (uint)auStack_11 & 3;
  puVar3 = (uint *)(auStack_11 + -uVar2);
  *puVar3 = *puVar3 & -1 << (4 - uVar2) * 8 | uVar4 >> uVar2 * 8;
  puVar1 = auStack_11 + 3;
  uVar2 = (uint)puVar1 & 3;
  *(uint *)(puVar1 + -uVar2) =
       *(uint *)(puVar1 + -uVar2) & 0xffffffffU >> (uVar2 + 1) * 8 | uVar4 << (3 - uVar2) * 8;
  protocol_sendcfg_receiver(auStack_38,0xe,1,0);
  protocol_send_v0(auStack_38,0x1706,local_20,0x13);
  return;
}


