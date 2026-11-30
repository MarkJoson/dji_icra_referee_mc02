/* 0043fb58 protocol_user_update_dynamic_router */
/* Renamed: param_1 -> route_key, param_2 -> target_key, param_3 -> route_info, param_4 -> cmd_id, bVar1 -> attr_bits, uVar2 -> now_ms, puVar3 -> entry, uVar4 -> module_id ... */

undefined4
protocol_user_update_dynamic_router(uint route_key,uint target_key,undefined4 route_info,undefined2 cmd_id)

{
  byte attr_bits;
  undefined4 now_ms;
  undefined4 *entry;
  uint module_id;
  undefined4 key_lo;
  uint target_key_lo;
  undefined4 route_info_lo;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define route_key_be (*( undefined4 * )( __frame + 0 )) /* was local_38 */
#define target_key_be (*( uint * )( __frame + 4 )) /* was local_34 */
#define route_info_be (*( undefined4 * )( __frame + 8 )) /* was local_30 */
#define flags_buf (*( char (*)[12] )( __frame + 16 )) /* was local_28 */

  char *flags_ptr;

  module_id = route_key >> 0x10 & 0x1f;
  target_key_lo = target_key;
  route_info_lo = route_info;
  if (p_protocol_update_route_cb != (code *)0x0) {
    flags_buf[0] = '\x01';
    route_info_lo._0_2_ = (undefined2)((uint)route_info >> 0x10);
    route_info_lo._2_1_ = (undefined1)((uint)route_info >> 8);
    flags_ptr = flags_buf;
    route_info_be = CONCAT22(route_info_lo._0_2_,CONCAT11(route_info_lo._2_1_,(undefined1)route_info_be));
    key_lo._0_2_ = (undefined2)(route_key >> 0x10);
    route_key_be = CONCAT22(key_lo._0_2_,cmd_id);
    target_key_be = target_key;
    (*p_protocol_update_route_cb)(route_key_be,target_key,route_info_be);
    if (flags_buf[0] == '\0') {
      return 0;
    }
  }
  pthread_mutex_lock((pthread_mutex_t *)protocol_router_mutex);
  entry = dynamic_route_table;
  do {
    if ((undefined4 **)entry == &dynamic_route_table) {
      key_lo._1_1_ = (byte)(route_key >> 0x10);
      attr_bits = key_lo._1_1_ & 0xe0;
      key_lo = CONCAT13((char)(route_key >> 0x18),CONCAT12(attr_bits | (byte)module_id,(short)route_key));
      protocol_port_get_send_object_from_static(key_lo,0,&route_key_be);
      if (route_key_be >> 0x18 != target_key >> 0x18) {
        entry = (undefined4 *)protocol_port_zalloc(0x18);
        *(undefined2 *)(entry + 2) = key_lo._0_2_;
        target_key_lo = CONCAT13((char)(target_key >> 0x18),target_key_lo._1_3_);
        memcpy((void *)((int)entry + 10),&target_key_lo,7);
        now_ms = protocol_port_get_time();
        entry[5] = now_ms;
        dynamic_route_table[1] = entry;
        *entry = dynamic_route_table;
        entry[1] = &dynamic_route_table;
        dynamic_route_table = entry;
      }
LAB_0043fce0:
      pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
      return 0;
    }
    if ((((uint)*(byte *)((int)entry + 10) == target_key >> 0x18) &&
        ((*(ushort *)(entry + 2) & 0x1f) == module_id)) &&
       ((uint)*(byte *)(entry + 2) == route_key >> 0x18)) {
      now_ms = protocol_port_get_time();
      entry[5] = now_ms;
      goto LAB_0043fce0;
    }
    entry = (undefined4 *)*entry;
  } while( true );
}


