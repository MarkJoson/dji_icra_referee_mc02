/* 00442be0 module_state_errno_fault_inuse_get */

char * module_state_errno_fault_inuse_get(char *param_1)

{
  uint extraout_v1;
  int iVar1;
  char cVar2;
  undefined1 auStack_30 [8];
  unsigned char __pad16[16]; unsigned char __frame[32];
#define local_28 (*( uint * )( __frame + 0 ))
#define local_24 (*( uint * )( __frame + 4 ))

  RobotState_ModuleGetInUse(auStack_30);
  local_28 = local_28 & DAT_01897f90;
  local_24 = local_24 & DAT_01897f94;
  iVar1 = 0;
  cVar2 = '\0';
  do {
    __lshrdi3(local_28,local_24,iVar1);
    if ((extraout_v1 & 1) != 0) {
      cVar2 = cVar2 + '\x01';
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x40);
  *param_1 = cVar2;
  *(uint *)(param_1 + 8) = local_28;
  *(uint *)(param_1 + 0xc) = local_24;
  return param_1;
}


