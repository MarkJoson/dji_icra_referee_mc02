/* 0043c07c protocol_remove_resend_node */

undefined4 protocol_remove_resend_node(undefined4 param_1,short param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined1 auStack_28 [8];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_20 (*( int (*)[3] )( __frame + 0 ))
  iVar2 = protocol_port_get_send_object(param_1,local_20,auStack_28,1);
  iVar1 = local_20[0];
  if (iVar2 == 0) {
    pthread_mutex_lock((pthread_mutex_t *)(local_20[0] + 0x1c));
    iVar5 = iVar1 + 8;
    iVar2 = *(int_u *)(iVar1 + 0xc);
    iVar1 = *(int_u *)(iVar2 + 4);
    while (iVar3 = iVar1, iVar2 != iVar5) {
      if (*(short_u *)(iVar2 + 0xe) == param_2) {
        if (*(code **)(iVar2 + 0x28) != (code *)0x0) {
          (**(code **)(iVar2 + 0x28))(iVar2);
        }
        *(undefined1 *)(iVar2 + 0x10) = 0xff;
        break;
      }
      iVar1 = *(int_u *)(iVar3 + 4);
      iVar2 = iVar3;
    }
    pthread_mutex_unlock((pthread_mutex_t *)(local_20[0] + 0x1c));
    uVar4 = 0;
    if (iVar2 == iVar5) {
      uVar4 = 0x10;
    }
  }
  else {
    uVar4 = 0x17;
  }
  return uVar4;
}


