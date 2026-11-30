/* 0043f858 protocol_port_get_send_object_from_dynamic */

undefined4 protocol_port_get_send_object_from_dynamic(undefined4 param_1,int_u *param_2,void *param_3)

{
  int iVar1;
  int_u *piVar2;
  int_u *piVar3;
  int_u *piVar4;
  ushort local_res0;
  
  pthread_mutex_lock((pthread_mutex_t *)protocol_router_mutex);
  piVar3 = dynamic_route_table;
  piVar4 = (int_u *)*dynamic_route_table;
  do {
    if ((int_u **)piVar3 == &dynamic_route_table) {
      pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
      return 0x20;
    }
    iVar1 = protocol_port_get_time();
    if ((uint)(iVar1 - piVar3[5]) < 0x7d1) {
      local_res0._0_1_ = (char)((uint)param_1 >> 0x18);
      if ((*(char *)(piVar3 + 2) == local_res0._0_1_) &&
         (local_res0 = (ushort)((uint)param_1 >> 0x10),
         (*(ushort *)(piVar3 + 2) & 0x1f) == (local_res0 & 0x1f))) {
        if (param_2 != (int_u *)0x0) {
          *param_2 = DAT_018935f4 + (uint)*(byte *)((int)piVar3 + 10) * 0x68;
        }
        if (param_3 != (void *)0x0) {
          memcpy(param_3,(void *)((int)piVar3 + 10),7);
        }
        pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
        return 0;
      }
    }
    else {
      piVar2 = (int_u *)piVar3[1];
      iVar1 = *piVar3;
      *(int_u **)(iVar1 + 4) = piVar2;
      *piVar2 = iVar1;
      protocol_port_free(piVar3);
    }
    piVar3 = piVar4;
    piVar4 = (int_u *)*piVar4;
  } while( true );
}


