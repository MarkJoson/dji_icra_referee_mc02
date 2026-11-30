/* 0043fe10 protocol_extract */

undefined4 protocol_extract(int param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  void *__s;
  short sVar7;
  undefined1 uVar8;
  int iVar6;
  ushort uVar9;
  int iVar10;
  int iVar11;
  undefined1 auStack_48 [4];
  unsigned char __pad16[16]; unsigned char __frame[65559];
#define local_44 (*( char * )( __frame + 0 ))
#define local_43 (*( char * )( __frame + 1 ))
#define local_42 (*( undefined2 * )( __frame + 2 ))
#define local_40 (*( undefined4 * )( __frame + 4 ))
#define local_3c (*( uint * )( __frame + 8 ))
#define local_38 (*( undefined4 * )( __frame + 12 ))
#define local_34 (*( undefined4 * )( __frame + 16 ))
#define local_30 (*( undefined2 * )( __frame + 20 ))

  iVar11 = param_1 + 8;
  iVar5 = fifo_s_isempty(iVar11);
  if (iVar5 != 0) {
    return 0x16;
  }
  iVar5 = 0;
  do {
    switch(*(undefined1 *)(param_1 + 0x48)) {
    case 0:
      while (iVar5 = fifo_s_isempty(iVar11), iVar5 == 0) {
        iVar5 = fifo_s_preread(iVar11,0);
        uVar8 = 1;
        if (iVar5 == 0x5a) goto LAB_00440410;
        fifo_s_get(iVar11);
        head_fail_num = head_fail_num + 1;
      }
      iVar5 = 6;
      goto LAB_004403ec;
    case 1:
      iVar6 = fifo_s_prereads(iVar11,auStack_48,0,4);
      iVar5 = 7;
      if (iVar6 == 4) {
        protocol_get_ver_datalen(&local_38,auStack_48);
        uVar9 = local_38._0_2_ & 0xfff;
        if (0x200 < uVar9) {
LAB_0043ff24:
          iVar5 = 8;
          goto LAB_0043ff98;
        }
        if ((local_38._0_1_ & 0xf0) != 0x10) {
          if (((local_38 & 0xf0000000) == 0) &&
             (sVar7 = protocol_hist_pack_head_tail_size(auStack_48), sVar7 != 0)) {
            *(ushort *)(param_1 + 0x3e) = uVar9 + 0x11;
            *(short_u *)(param_1 + 0x3c) = 0x11 - sVar7;
            iVar5 = 0x1b;
            goto LAB_0043ff98;
          }
          goto LAB_0043ff24;
        }
        iVar5 = verify_crc8(auStack_48,4);
        if (iVar5 != 1) goto LAB_0043ff24;
        *(ushort *)(param_1 + 0x3e) = uVar9 + 0x11;
        *(undefined2 *)(param_1 + 0x3c) = 0;
        iVar5 = 0;
      }
      else {
LAB_0043ff98:
        if (iVar5 != 0x1b) {
          if (iVar5 != 8) break;
          unpack_crc8_fail_num = unpack_crc8_fail_num + 1;
          fifo_s_get(iVar11);
          *(undefined1 *)(param_1 + 0x48) = 0;
          goto LAB_004403ec;
        }
      }
      *(undefined1 *)(param_1 + 0x48) = 2;
      __s = (void *)protocol_port_zalloc(*(undefined2 *)(param_1 + 0x3e));
      *(void **)(param_1 + 0x38) = __s;
      if (__s == (void *)0x0) {
        return 0xf;
      }
      memset(__s,0,(uint)*(ushort *)(param_1 + 0x3c));
      break;
    case 2:
      if (*(int_u *)(param_1 + 0x38) == 0) {
        return 0x13;
      }
      sVar7 = fifo_s_gets(iVar11,*(int_u *)(param_1 + 0x38) + (uint)*(ushort *)(param_1 + 0x3c),
                          (uint)*(ushort *)(param_1 + 0x3e) - (uint)*(ushort *)(param_1 + 0x3c));
      uVar9 = sVar7 + *(short_u *)(param_1 + 0x3c);
      *(ushort *)(param_1 + 0x3c) = uVar9;
      uVar8 = 3;
      if (uVar9 < *(ushort *)(param_1 + 0x3e)) {
        return 7;
      }
LAB_00440410:
      *(undefined1 *)(param_1 + 0x48) = uVar8;
      iVar5 = 0;
      goto LAB_004403ec;
    case 3:
      iVar6 = verify_crc16(*(undefined4 *)(param_1 + 0x38),*(undefined2 *)(param_1 + 0x3e));
      if ((iVar6 == 0) && (iVar6 = protocol_hist_pack_verify(param_1), iVar6 != 0)) {
        *(undefined2 *)(param_1 + 0x3c) = 0;
        unpack_crc16_fail_num = unpack_crc16_fail_num + 1;
        *(undefined2 *)(param_1 + 0x3e) = 0;
        goto LAB_004403c8;
      }
      *(undefined1 *)(param_1 + 0x48) = 4;
      break;
    case 4:
      unpack_success_num = unpack_success_num + 1;
      protocol_get_pack_desc(*(undefined4 *)(param_1 + 0x38),auStack_48);
      cVar4 = local_43;
      cVar3 = local_44;
      protocol_get_local_robo_info(&local_38);
      if (((local_38._0_1_ == cVar3) || (iVar5 = 9, cVar3 == -1)) &&
         ((local_38._1_1_ == cVar4 || (iVar5 = 10, cVar4 == -1)))) {
        protocol_user_update_dynamic_router
                  (local_40,*(undefined4 *)(param_1 + 0x41),
                   ((uint)*(byte *)(param_1 + 0x47) |
                   (uint)*(byte *)(param_1 + 0x46) << 8 | (uint)*(byte *)(param_1 + 0x45) << 0x10)
                   << 8,local_3c >> 8 & 0xffff);
        local_30 = local_42;
        protocol_get_local_module_info(&local_38);
        iVar6 = memcmp(&local_30,&local_38,2);
        iVar5 = 0;
        if (iVar6 != 0) {
          if (local_30._0_1_ != -1) {
            iVar5 = 0xc;
            if (local_38._0_1_ != local_30._0_1_) goto LAB_004401c8;
          }
          if (((((byte)local_30 & 0xe0) == 0xe0) ||
              (iVar5 = 0xc, (((byte)local_30 ^ local_38._1_1_) & 0xe0) == 0)) &&
             (iVar5 = 0xb, ((byte)local_30 & 0x1f) != 0x1f)) {
            iVar5 = 0xc - (uint)((((byte)local_30 ^ local_38._1_1_) & 0x1f) == 0);
          }
        }
LAB_004401c8:
        if (iVar5 - 0xbU < 2) {
          iVar10 = *(int_u *)(param_1 + 0x38);
          uVar8 = *(undefined1 *)(param_1 + 0x41);
          local_34 = 0;
          local_38 = 0;
          iVar6 = protocol_get_pack_length(iVar10,&local_34,&local_38);
          if (iVar6 == 0) {
            protocol_pack_forward(iVar10 + local_38,local_34,uVar8);
          }
          if (iVar5 == 0xb) {
LAB_00440230:
            protocol_hist_tsfm_to_new_v(*(undefined4 *)(param_1 + 0x38));
            iVar6 = *(int_u *)(param_1 + 0x38);
            if ((local_3c & 0x80000000) == 0) {
              protocol_get_ver_datalen(&local_38,iVar6);
              if ((*(byte *)(iVar6 + 0xc) & 0x60) == 0x20) {
                protocol_pack_ack_send(iVar6);
              }
              if ((*(byte *)(iVar6 + 0xc) & 7) != 0) {
                protocol_decrypt(iVar6 + 0xd,iVar6 + 0xd,(local_38._0_2_ & 0xfff) + 2);
              }
              uVar2 = *(undefined2 *)(iVar6 + 1);
              *(char *)(iVar6 + 1) = (char)uVar2;
              uVar8 = *(undefined1 *)(iVar6 + 10);
              *(char *)(iVar6 + 2) = (char)((ushort)uVar2 >> 8);
              *(undefined1 *)(iVar6 + 10) = *(undefined1 *)(iVar6 + 0xb);
              uVar1 = *(undefined1 *)(iVar6 + 0xd);
              *(undefined1 *)(iVar6 + 0xb) = uVar8;
              *(undefined1 *)(iVar6 + 0xd) = *(undefined1 *)(iVar6 + 0xe);
              *(undefined1 *)(iVar6 + 0xe) = uVar1;
              protocol_port_cmd_handler(iVar6);
              protocol_link_test_pack_handle(*(undefined4 *)(param_1 + 0x38));
            }
            else {
              protocol_get_ver_datalen(&local_34,iVar6);
              if ((*(byte *)(iVar6 + 0xc) & 7) != 0) {
                protocol_decrypt(iVar6 + 0xd,iVar6 + 0xd,(local_34._0_2_ & 0xfff) + 2);
              }
              local_38 = CONCAT13(*(undefined1 *)(iVar6 + 0xf),
                                  CONCAT12(*(undefined1 *)(iVar6 + 0x10),local_38._2_2_));
              local_38 = CONCAT22(local_38._0_2_ >> 8 | local_38._0_2_ << 8,local_38._2_2_);
              protocol_remove_resend_node((uint)*(ushort *)(iVar6 + 8) << 0x10);
            }
          }
        }
        else if (iVar5 == 0) goto LAB_00440230;
      }
LAB_004403c8:
      protocol_port_free(*(undefined4 *)(param_1 + 0x38));
      *(undefined1 *)(param_1 + 0x48) = 0;
    }
    if (iVar5 == 7) {
      return 7;
    }
    if (iVar5 == 0x13) {
      return 0x13;
    }
LAB_004403ec:
    if (iVar5 == 6) {
      return 6;
    }
  } while( true );
}


