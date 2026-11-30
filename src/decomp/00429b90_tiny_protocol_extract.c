/* 00429b90 tiny_protocol_extract */

undefined4 tiny_protocol_extract(int param_1)

{
  int iVar1;
  void *__s;
  short sVar3;
  undefined1 uVar4;
  int iVar2;
  ushort uVar5;
  int iVar6;
  undefined1 auStack_30 [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_2c (*( ushort (*)[4] )( __frame + 0 ))
  iVar6 = param_1 + 8;
  iVar1 = fifo_s_isempty(iVar6);
  if (iVar1 != 0) {
    return 0x16;
  }
  iVar1 = 0;
  do {
    switch(*(undefined1 *)(param_1 + 0x48)) {
    case 0:
      while (iVar1 = fifo_s_isempty(iVar6), iVar1 == 0) {
        iVar1 = fifo_s_preread(iVar6,0);
        uVar4 = 1;
        if (iVar1 == 0x5a) goto LAB_00429e7c;
        fifo_s_get(iVar6);
        DAT_0049178c = DAT_0049178c + 1;
      }
      iVar1 = 6;
      goto LAB_00429e5c;
    case 1:
      iVar2 = fifo_s_prereads(iVar6,auStack_30,0,4);
      iVar1 = 7;
      if (iVar2 == 4) {
        protocol_get_ver_datalen(local_2c,auStack_30);
        uVar5 = local_2c[0] & 0xfff;
        if (0x200 < uVar5) {
LAB_00429ca0:
          iVar1 = 8;
          goto LAB_00429d14;
        }
        if ((local_2c[0]._0_1_ & 0xf0) != 0x10) {
          if (((local_2c[0] & 0xf000) == 0) &&
             (sVar3 = protocol_hist_pack_head_tail_size(auStack_30), sVar3 != 0)) {
            *(ushort *)(param_1 + 0x3e) = uVar5 + 0x11;
            *(short_u *)(param_1 + 0x3c) = 0x11 - sVar3;
            iVar1 = 0x1b;
            goto LAB_00429d14;
          }
          goto LAB_00429ca0;
        }
        iVar1 = verify_crc8(auStack_30,4);
        if (iVar1 != 1) goto LAB_00429ca0;
        *(ushort *)(param_1 + 0x3e) = uVar5 + 0x11;
        *(undefined2 *)(param_1 + 0x3c) = 0;
        iVar1 = 0;
      }
      else {
LAB_00429d14:
        if (iVar1 != 0x1b) {
          if (iVar1 != 8) break;
          DAT_00491784 = DAT_00491784 + 1;
          fifo_s_get(iVar6);
          *(undefined1 *)(param_1 + 0x48) = 0;
          goto LAB_00429e5c;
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
      sVar3 = fifo_s_gets(iVar6,*(int_u *)(param_1 + 0x38) + (uint)*(ushort *)(param_1 + 0x3c),
                          (uint)*(ushort *)(param_1 + 0x3e) - (uint)*(ushort *)(param_1 + 0x3c));
      uVar5 = sVar3 + *(short_u *)(param_1 + 0x3c);
      *(ushort *)(param_1 + 0x3c) = uVar5;
      uVar4 = 3;
      if (uVar5 < *(ushort *)(param_1 + 0x3e)) {
        return 7;
      }
LAB_00429e7c:
      *(undefined1 *)(param_1 + 0x48) = uVar4;
      goto LAB_00429e84;
    case 3:
      iVar2 = verify_crc16(*(undefined4 *)(param_1 + 0x38),*(undefined2 *)(param_1 + 0x3e));
      if ((iVar2 == 0) && (iVar2 = protocol_hist_pack_verify(param_1), iVar2 != 0)) {
        DAT_00491780 = DAT_00491780 + 1;
        *(undefined2 *)(param_1 + 0x3c) = 0;
        *(undefined2 *)(param_1 + 0x3e) = 0;
        protocol_port_free(*(undefined4 *)(param_1 + 0x38));
        *(undefined1 *)(param_1 + 0x48) = 0;
      }
      else {
        *(undefined1 *)(param_1 + 0x48) = 4;
      }
      break;
    case 4:
      DAT_00491788 = DAT_00491788 + 1;
      tiny_protocol_handler(*(undefined4 *)(param_1 + 0x38),*(undefined2 *)(param_1 + 0x3e));
      protocol_port_free(*(undefined4 *)(param_1 + 0x38));
      *(undefined1 *)(param_1 + 0x48) = 0;
LAB_00429e84:
      iVar1 = 0;
      goto LAB_00429e5c;
    }
    if (iVar1 == 7) {
      return 7;
    }
    if (iVar1 == 0x13) {
      return 0x13;
    }
LAB_00429e5c:
    if (iVar1 == 6) {
      return 6;
    }
  } while( true );
}


