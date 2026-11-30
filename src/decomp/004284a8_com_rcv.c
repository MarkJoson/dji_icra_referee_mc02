/* 004284a8 com_rcv */

void com_rcv(void)

{ extern void dbgv(const char*,unsigned); static int fdshown;

  int iVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined1 auStack_10a8 [4096];
  unsigned char __pad16[16]; unsigned char __frame[3579];
#define local_a8 (*( fd_set * )( __frame + 0 ))
#define local_26 (*( short_u * )( __frame + 130 ))
#define local_18 (*( undefined4 * )( __frame + 144 ))
  undefined1 auStack_28 [2];

  uint uStack_14;
  
  if (((DAT_004916c8 != '\0') && (iVar1 = com_usb_deinit(), iVar1 == 0)) &&
     (iVar1 = com_usb_init(), iVar1 != -1)) {
    DAT_004916c8 = '\0';
  }
  if(!fdshown){ fdshown=1; dbgv("fds_80",DAT_00489880); dbgv("fds_84",DAT_00489884); dbgv("fds_88",DAT_00489888); dbgv("fds_8c",DAT_0048988c); dbgv("fds_90",DAT_00489890); }
  iVar1 = 0;
  do {
    puVar5 = (undefined4 *)((int)local_a8.fds_bits + iVar1);
    iVar1 = iVar1 + 4;
    *puVar5 = 0;
  } while (iVar1 != 0x80);
  puVar2 = &DAT_00489880;
  uVar6 = 0;
  do {
    uVar4 = *puVar2;
    if ((-1 < (int)uVar4) &&
       (local_a8.fds_bits[uVar4 >> 5] = local_a8.fds_bits[uVar4 >> 5] | 1 << (uVar4 & 0x1f),
       (int)uVar6 < (int)uVar4)) {
      uVar6 = uVar4;
    }
    puVar2 = puVar2 + 1;
  } while (puVar2 != (uint *)((uchar_u *)&DAT_00489890 + 4));
  iVar1 = select(uVar6 + 1,&local_a8,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
  if (iVar1 == -1) {
    err_ret("com read select error");
  }
  if (0 < (int)DAT_00489884) {
    if ((local_a8.fds_bits[DAT_00489884 >> 5] >> (DAT_00489884 & 0x1f) & 1U) != 0) {
      local_18 = 0x1ffffff;
      uStack_14 = CONCAT13(0xff,uStack_14._1_3_);
      uStack_14 = uStack_14 | 0xffff00;
      local_a8.fds_bits[DAT_00489884 >> 5] =
           ~(1 << (DAT_00489884 & 0x1f)) & local_a8.fds_bits[DAT_00489884 >> 5];
      uVar3 = com_usb_read(auStack_10a8,0x1000);
      protocol_user_rcv_data(auStack_10a8,uVar3,local_18,uStack_14);
    }
  }
  if (0 < (int)DAT_00489880) {
    if ((local_a8.fds_bits[DAT_00489880 >> 5] >> (DAT_00489880 & 0x1f) & 1U) != 0) {
      local_18 = 0xffffff;
      uStack_14 = CONCAT13(0xff,uStack_14._1_3_);
      uStack_14 = uStack_14 | 0xffff00;
      local_a8.fds_bits[DAT_00489880 >> 5] =
           ~(1 << (DAT_00489880 & 0x1f)) & local_a8.fds_bits[DAT_00489880 >> 5];
      uVar3 = com_uart1_read(auStack_10a8,0x1000);
      protocol_user_rcv_data(auStack_10a8,uVar3,local_18,uStack_14);
    }
  }
  if (0 < (int)DAT_00489888) {
    if ((local_a8.fds_bits[DAT_00489888 >> 5] >> (DAT_00489888 & 0x1f) & 1U) != 0) {
      local_18 = 0x2ffffff;
      uStack_14 = CONCAT13(0xff,uStack_14._1_3_);
      uStack_14 = uStack_14 | 0xffff00;
      local_a8.fds_bits[DAT_00489888 >> 5] =
           ~(1 << (DAT_00489888 & 0x1f)) & local_a8.fds_bits[DAT_00489888 >> 5];
      uVar3 = com_svrsock_read(auStack_10a8,0x1000,auStack_28);
      if (local_26 == -0xd69) {
        local_18 = CONCAT13(6,local_18._1_3_);
      }
      protocol_user_rcv_data(auStack_10a8,uVar3,local_18,uStack_14);
    }
  }
  if (0 < (int)DAT_0048988c) {
    if ((local_a8.fds_bits[DAT_0048988c >> 5] >> (DAT_0048988c & 0x1f) & 1U) != 0) {
      local_18 = 0x3ffffff;
      uStack_14 = CONCAT13(0xff,uStack_14._1_3_);
      uStack_14 = uStack_14 | 0xffff00;
      local_a8.fds_bits[DAT_0048988c >> 5] =
           ~(1 << (DAT_0048988c & 0x1f)) & local_a8.fds_bits[DAT_0048988c >> 5];
      uVar3 = com_svrsock_read_rmtool(auStack_10a8,0x1000);
      protocol_user_rcv_data(auStack_10a8,uVar3,local_18,uStack_14);
    }
  }
  return;
}


