/* 00417fa0 FUN_00417fa0 */

void FUN_00417fa0(undefined4 *param_1)

{
  int iVar1;
  char *__s1;
  undefined1 auStack_30 [24];
  unsigned char __pad16[16]; unsigned char __frame[5653];
#define local_18 (*( undefined1 * )( __frame + 0 ))
#define local_17 (*( undefined1 * )( __frame + 1 ))
#define local_16 (*( char * )( __frame + 2 ))
#define local_15 (*( char * )( __frame + 3 ))

  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) {
    return;
  }
  __s1 = (char *)*param_1;
  iVar1 = strncmp(__s1,"RFIDWriteRedSetupPage",0x16);
  if (iVar1 != 0) {
    iVar1 = strncmp(__s1,"RFIDWriteBlueSetupPage",0x17);
    local_17 = 2;
    if (iVar1 == 0) goto LAB_00418010;
    iVar1 = strncmp(__s1,"RFIDWriteICRASetupPage",0x17);
    if (iVar1 == 0) {
      local_15 = *(char *)(param_1 + 1);
      local_17 = 0;
      local_16 = local_15 + '\x0f';
      local_18 = 1;
      goto LAB_00418120;
    }
    local_15 = '\0';
    local_16 = '\0';
    local_17 = 0;
    goto LAB_0041811c;
  }
  local_17 = 1;
LAB_00418010:
  switch(*(char *)(param_1 + 1) + -1) {
  case '\0':
    local_15 = '\0';
    goto LAB_00418108;
  case '\x01':
    local_15 = '\x01';
    goto LAB_00418108;
  case '\x02':
    local_15 = '\x02';
LAB_00418108:
    local_16 = '\x01';
    break;
  case '\x03':
    local_15 = '\0';
    local_16 = '\x02';
    break;
  case '\x04':
    local_15 = '\0';
    local_16 = '\x03';
    break;
  case '\x05':
    local_15 = '\x01';
    goto LAB_0041808c;
  case '\x06':
    local_15 = '\x02';
LAB_0041808c:
    local_16 = '\x04';
    break;
  case '\a':
    local_15 = '\0';
    local_16 = '\x05';
    break;
  case '\b':
    local_15 = '\0';
    local_16 = '\x06';
    break;
  case '\t':
    local_15 = '\0';
    goto LAB_004180c0;
  case '\n':
    local_15 = '\x01';
    goto LAB_004180c0;
  case '\v':
    local_15 = '\x02';
LAB_004180c0:
    local_16 = '\a';
    break;
  case '\f':
    local_15 = '\0';
    local_16 = '\b';
    break;
  default:
    local_15 = '\0';
    local_16 = '\0';
  }
LAB_0041811c:
  local_18 = 0;
LAB_00418120:
  protocol_sendcfg_receiver(auStack_30,4,7,0x1f);
  protocol_sendcfg_attr(auStack_30,1,0,0,0);
  protocol_sendcfg_version(auStack_30,1);
  protocol_send(auStack_30,0x1605,&local_18,8);
  sleepms(500);
  protocol_send(auStack_30,0x1606,0,0);
  UiPageCleanEvent(param_1,4);
  return;
}


