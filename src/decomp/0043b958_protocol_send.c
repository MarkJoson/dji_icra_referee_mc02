/* 0043b958 protocol_send */

/* Callback fields of v0 send sessions are sometimes left uninitialized by
   callers, so a raw stack value can land in a node and be called later.
   Keep only pointers that really point into .text; anything else -> 0. */
static int text_cb(int v)
{
  return ((uint)v - 0x400000u < (uint)&__gold_rodata - 0x400000u) ? v : 0;
}

undefined4 protocol_send(short_u *param_1,uint param_2,ushort *param_3,uint param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  int iVar5;
  int_u *piVar6;
  int iVar7;
  undefined1 uVar8;
  undefined4 uVar9;
  ushort uVar10;
  int_u *piVar11;
  undefined1 auStack_40 [8];
  int_u *local_38;
  unsigned char __pad16[16]; unsigned char __frame[240];
#define local_34 (*( undefined1 * )( __frame + 0 ))
#define local_30 (*( undefined4 (*)[2] )( __frame + 4 ))
  undefined1 uStack_33;

  local_38 = (int_u *)0x0;
  if (0x200 < param_4) {
    return 0x1f;
  }
  protocol_get_local_module_info(local_30);
  iVar5 = protocol_port_get_send_object_with_callback
                    ((uint)(ushort)param_1[1] << 0x10,local_30[0],param_2 & 0xffff,&local_38,
                     auStack_40);
  if (iVar5 != 0) {
    return 0x17;
  }
  if (*param_1 == 1) {
    iVar5 = 0x11;
  }
  else {
    if (*param_1 != 0) {
      return 0xf;
    }
    iVar5 = protocol_hist_pack_head_tail_size();
    if (iVar5 == 0) {
      return 0xf;
    }
  }
  iVar5 = param_4 + 0x2c + iVar5;
  if ((iVar5 == 0) || (piVar6 = (int_u *)protocol_port_zalloc(iVar5), piVar6 == (int_u *)0x0)) {
    return 0xf;
  }
  piVar11 = piVar6 + 0xb;
  if ((*(uint *)(param_1 + 4) & 0x800000) == 0) {
    pthread_mutex_lock((pthread_mutex_t *)(local_38 + 7));
    uVar10 = *(ushort *)(local_38 + 5);
    *(ushort *)(local_38 + 5) = uVar10 + 1;
    pthread_mutex_unlock((pthread_mutex_t *)(local_38 + 7));
  }
  else {
    uVar10 = *param_3 >> 8 | *param_3 << 8;
  }
  uVar8 = (undefined1)param_4;
  bVar4 = (byte)(param_4 >> 8);
  uVar2 = (undefined1)(uVar10 >> 8);
  uVar3 = (undefined1)((param_2 & 0xffff) >> 8);
  if (*param_1 == 1) {
    protocol_get_local_module_info(&local_34);
    *(undefined1 *)(piVar6 + 0xb) = 0x5a;
    *(byte *)((int)piVar6 + 0x2d) = (char)*param_1 << 4 | bVar4 & 0xf;
    *(undefined1 *)((int)piVar6 + 0x2e) = uVar8;
    *(undefined1 *)(piVar6 + 0xc) = *(undefined1 *)(param_1 + 2);
    *(undefined1 *)((int)piVar6 + 0x31) = *(undefined1 *)((int)param_1 + 5);
    *(undefined1 *)(piVar6 + 0xd) = local_34;
    *(undefined1 *)((int)piVar6 + 0x35) = uStack_33;
    *(undefined1 *)((int)piVar6 + 0x32) = *(undefined1 *)(param_1 + 1);
    *(undefined1 *)((int)piVar6 + 0x33) = *(undefined1 *)((int)param_1 + 3);
    *(undefined1 *)(piVar6 + 0xe) = *(undefined1 *)((int)param_1 + 9);
    *(char *)((int)piVar6 + 0x39) = (char)param_2;
    *(char *)((int)piVar6 + 0x36) = (char)uVar10;
    uVar1 = *(undefined1 *)((int)piVar6 + 0x2d);
    *(undefined1 *)((int)piVar6 + 0x37) = uVar2;
    *(undefined1 *)((int)piVar6 + 0x2d) = uVar8;
    *(undefined1 *)((int)piVar6 + 0x3a) = uVar3;
    *(undefined1 *)((int)piVar6 + 0x2e) = uVar1;
    memcpy((void *)((int)piVar6 + 0x3b),param_3,param_4);
    if (((param_1[4] & 7U) != 0) &&
       (iVar7 = protocol_encrypt((int)piVar6 + 0x39,(int)piVar6 + 0x39,param_4 + 2), iVar7 == 0x19))
    {
      *(byte *)(piVar6 + 0xe) = *(byte *)(piVar6 + 0xe) & 0xf8;
    }
    append_crc8(piVar11,4);
    iVar7 = param_4 + 0x11;
  }
  else {
    if (*param_1 != 0) {
      uVar9 = 0x1c;
      *(ushort *)((int)piVar6 + 0xe) = uVar10;
      goto LAB_0043bd28;
    }
    protocol_get_local_module_info(&local_34);
    *(undefined1 *)(piVar6 + 0xb) = 0x5a;
    *(byte *)((int)piVar6 + 0x2d) = bVar4 & 0xf;
    *(undefined1 *)((int)piVar6 + 0x2e) = uVar8;
    *(undefined1 *)((int)piVar6 + 0x31) = *(undefined1 *)(param_1 + 2);
    *(undefined1 *)((int)piVar6 + 0x32) = *(undefined1 *)((int)param_1 + 5);
    *(undefined1 *)((int)piVar6 + 0x33) = *(undefined1 *)(param_1 + 1);
    bVar4 = (byte)*(undefined4 *)param_1 & 0xe0;
    *(byte *)(piVar6 + 0xd) = *(byte *)(piVar6 + 0xd) & 0x1f | bVar4;
    *(byte *)(piVar6 + 0xd) = bVar4 | (byte)*(undefined4 *)param_1 & 0x1f;
    *(undefined1 *)((int)piVar6 + 0x35) = local_34;
    *(byte *)((int)piVar6 + 0x36) = *(byte *)((int)piVar6 + 0x36) & 0x1f | (byte)_local_34 & 0xe0;
    *(byte *)((int)piVar6 + 0x36) = (byte)_local_34;
    *(char *)((int)piVar6 + 0x37) = (char)param_2;
    *(char *)((int)piVar6 + 0x2f) = (char)uVar10;
    uVar1 = *(undefined1 *)((int)piVar6 + 0x2d);
    *(undefined1 *)(piVar6 + 0xc) = uVar2;
    *(undefined1 *)((int)piVar6 + 0x2d) = uVar8;
    *(undefined1 *)(piVar6 + 0xe) = uVar3;
    *(undefined1 *)((int)piVar6 + 0x2e) = uVar1;
    memcpy((void *)((int)piVar6 + 0x3a),param_3,param_4);
    append_crc8(piVar11,0xe);
    iVar7 = param_4 + 0x10;
  }
  append_crc16(piVar11,iVar7);
  *(ushort *)((int)piVar6 + 0xe) = uVar10;
  uVar9 = 0;
LAB_0043bd28:
  piVar6[2] = (int)piVar11;
  *(short_u *)(piVar6 + 3) = (short)iVar5 + -0x2c;
  uVar2 = *(undefined1 *)(param_1 + 4);
  piVar6[7] = 0;
  *(undefined1 *)(piVar6 + 4) = uVar2;
  *(short_u *)((int)piVar6 + 0x1a) = param_1[3];
  *(undefined1 *)((int)piVar6 + 0x12) = 7;
  piVar6[8] = text_cb(*(int_u *)(param_1 + 6));
  piVar6[9] = text_cb(*(int_u *)(param_1 + 8));
  piVar6[10] = text_cb(*(int_u *)(param_1 + 10));
  memcpy((void *)((int)piVar6 + 0x13),auStack_40,7);
  *(undefined1 *)((int)piVar6 + 0x11) = 0;
  if (*param_1 == 0) {
    *(undefined1 *)(piVar6 + 4) = 1;
  }
  pthread_mutex_lock((pthread_mutex_t *)(local_38 + 7));
  iVar5 = *local_38;
  *(int_u **)(iVar5 + 4) = piVar6;
  *piVar6 = iVar5;
  piVar6[1] = (int)local_38;
  *local_38 = (int)piVar6;
  *(char *)((int)local_38 + 0x16) = *(char *)((int)local_38 + 0x16) + '\x01';
  pthread_mutex_unlock((pthread_mutex_t *)(local_38 + 7));
  protocol_add_send_node_callback(local_38,(uint)(ushort)param_1[1] << 0x10);
  return uVar9;
}


