/* 0043fb58 protocol_user_update_dynamic_router */

undefined4
protocol_user_update_dynamic_router(uint param_1,uint param_2,undefined4 param_3,undefined2 param_4)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 local_res0;
  uint local_res4;
  undefined4 local_res8;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_38 (*( undefined4 * )( __frame + 0 ))
#define local_34 (*( uint * )( __frame + 4 ))
#define local_30 (*( undefined4 * )( __frame + 8 ))
#define local_28 (*( char (*)[12] )( __frame + 16 ))

  char *local_2c;

  uVar4 = param_1 >> 0x10 & 0x1f;
  local_res4 = param_2;
  local_res8 = param_3;
  if (DAT_018935fc != (code *)0x0) {
    local_28[0] = '\x01';
    local_res8._0_2_ = (undefined2)((uint)param_3 >> 0x10);
    local_res8._2_1_ = (undefined1)((uint)param_3 >> 8);
    local_2c = local_28;
    local_30 = CONCAT22(local_res8._0_2_,CONCAT11(local_res8._2_1_,(undefined1)local_30));
    local_res0._0_2_ = (undefined2)(param_1 >> 0x10);
    local_38 = CONCAT22(local_res0._0_2_,param_4);
    local_34 = param_2;
    (*DAT_018935fc)(local_38,param_2,local_30);
    if (local_28[0] == '\0') {
      return 0;
    }
  }
  pthread_mutex_lock((pthread_mutex_t *)protocol_router_mutex);
  puVar3 = dynamic_route_table;
  do {
    if ((undefined4 **)puVar3 == &dynamic_route_table) {
      local_res0._1_1_ = (byte)(param_1 >> 0x10);
      bVar1 = local_res0._1_1_ & 0xe0;
      local_res0 = CONCAT13((char)(param_1 >> 0x18),CONCAT12(bVar1 | (byte)uVar4,(short)param_1));
      protocol_port_get_send_object_from_static(local_res0,0,&local_38);
      if (local_38 >> 0x18 != param_2 >> 0x18) {
        puVar3 = (undefined4 *)protocol_port_zalloc(0x18);
        *(undefined2 *)(puVar3 + 2) = local_res0._0_2_;
        local_res4 = CONCAT13((char)(param_2 >> 0x18),local_res4._1_3_);
        memcpy((void *)((int)puVar3 + 10),&local_res4,7);
        uVar2 = protocol_port_get_time();
        puVar3[5] = uVar2;
        dynamic_route_table[1] = puVar3;
        *puVar3 = dynamic_route_table;
        puVar3[1] = &dynamic_route_table;
        dynamic_route_table = puVar3;
      }
LAB_0043fce0:
      pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
      return 0;
    }
    if ((((uint)*(byte *)((int)puVar3 + 10) == param_2 >> 0x18) &&
        ((*(ushort *)(puVar3 + 2) & 0x1f) == uVar4)) &&
       ((uint)*(byte *)(puVar3 + 2) == param_1 >> 0x18)) {
      uVar2 = protocol_port_get_time();
      puVar3[5] = uVar2;
      goto LAB_0043fce0;
    }
    puVar3 = (undefined4 *)*puVar3;
  } while( true );
}


