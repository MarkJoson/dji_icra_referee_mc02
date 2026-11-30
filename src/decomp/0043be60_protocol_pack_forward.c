/* 0043be60 protocol_pack_forward */

int protocol_pack_forward(void *param_1,size_t param_2,char param_3)

{
  short sVar1;
  int iVar2;
  int_u *__s;
  int iVar3;
  undefined1 auStack_40 [6];
  unsigned char __pad16[16]; unsigned char __frame[65557];
#define local_3a (*( undefined2 * )( __frame + 0 ))
#define local_38 (*( undefined4 * )( __frame + 2 ))
#define local_34 (*( uint * )( __frame + 6 ))
#define local_30 (*( char (*)[8] )( __frame + 10 ))

  int_u *local_28 [2];
  
  protocol_get_pack_desc(param_1,auStack_40);
  iVar2 = protocol_port_get_send_object_with_callback
                    ((uint)local_3a << 0x10,local_38,local_34 >> 8 & 0xffff,local_28,local_30);
  if (local_30[0] != param_3) {
    if ((local_3a._0_1_ != -1) && (((byte)local_3a & 0x1f) != 0x1f)) {
      param_3 = '\a';
    }
    if (iVar2 == 0) {
      __s = (int_u *)protocol_port_zalloc(param_2 + 0x2c);
      if (__s == (int_u *)0x0) {
        iVar2 = 0xf;
      }
      else {
        memcpy(__s + 0xb,param_1,param_2);
        memset(__s,0,0x2c);
        __s[2] = (int)(__s + 0xb);
        *(short_u *)(__s + 3) = (short)param_2;
        *(undefined1 *)(__s + 4) = 1;
        *(char *)((int)__s + 0x12) = param_3;
        memcpy((void *)((int)__s + 0x13),local_30,7);
        pthread_mutex_lock((pthread_mutex_t *)(local_28[0] + 7));
        sVar1 = *(short_u *)(local_28[0] + 5);
        *(short_u *)(local_28[0] + 5) = sVar1 + 1;
        *(short_u *)((int)__s + 0xe) = sVar1;
        iVar3 = *local_28[0];
        *(int_u **)(iVar3 + 4) = __s;
        *__s = iVar3;
        __s[1] = (int)local_28[0];
        *local_28[0] = (int)__s;
        *(char *)((int)local_28[0] + 0x16) = *(char *)((int)local_28[0] + 0x16) + '\x01';
        pthread_mutex_unlock((pthread_mutex_t *)(local_28[0] + 7));
        protocol_add_send_node_callback(local_28[0],(uint)local_3a << 0x10);
      }
    }
    else {
      iVar2 = 0x17;
    }
  }
  return iVar2;
}


