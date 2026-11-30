/* 004287fc com_forword */

void com_forword(void)

{
  int iVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined1 auStack_10a0 [4096];
  unsigned char __pad16[16]; unsigned char __frame[4240];
#define local_a0 (*( fd_set * )( __frame + 0 ))
#define local_20 (*( undefined4 * )( __frame + 128 ))

  uint uStack_1c;
  
  if (((DAT_004916c8 != '\0') && (iVar1 = com_usb_deinit(), iVar1 == 0)) &&
     (iVar1 = com_usb_init(), iVar1 != -1)) {
    DAT_004916c8 = '\0';
  }
  iVar1 = 0;
  do {
    puVar5 = (undefined4 *)((int)local_a0.fds_bits + iVar1);
    iVar1 = iVar1 + 4;
    *puVar5 = 0;
  } while (iVar1 != 0x80);
  puVar2 = &DAT_00489880;
  uVar6 = 0;
  do {
    uVar4 = *puVar2;
    if ((-1 < (int)uVar4) &&
       (local_a0.fds_bits[uVar4 >> 5] = local_a0.fds_bits[uVar4 >> 5] | 1 << (uVar4 & 0x1f),
       (int)uVar6 < (int)uVar4)) {
      uVar6 = uVar4;
    }
    puVar2 = puVar2 + 1;
  } while (puVar2 != (uint *)0x489894);
  iVar1 = select(uVar6 + 1,&local_a0,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
  if (iVar1 == -1) {
    err_ret("com read select error");
  }
  iVar1 = get_forword_mode();
  if (iVar1 == 1) {
    if ((int)DAT_00489884 < 1) goto LAB_004289d4;
    if ((local_a0.fds_bits[DAT_00489884 >> 5] >> (DAT_00489884 & 0x1f) & 1U) == 0)
    goto LAB_004289d4;
    local_a0.fds_bits[DAT_00489884 >> 5] =
         ~(1 << (DAT_00489884 & 0x1f)) & local_a0.fds_bits[DAT_00489884 >> 5];
    uVar3 = com_usb_read(auStack_10a0,0x1000);
  }
  else {
    iVar1 = get_forword_mode();
    if ((iVar1 != 2) || ((int)DAT_00489888 < 1)) goto LAB_004289d4;
    if ((local_a0.fds_bits[DAT_00489888 >> 5] >> (DAT_00489888 & 0x1f) & 1U) == 0)
    goto LAB_004289d4;
    local_a0.fds_bits[DAT_00489888 >> 5] =
         ~(1 << (DAT_00489888 & 0x1f)) & local_a0.fds_bits[DAT_00489888 >> 5];
    uVar3 = com_svrsock_read(auStack_10a0,0x1000,&local_20);
  }
  FUN_00427ea4(auStack_10a0,uVar3,&DAT_004916c4);
  com_uart1_write(auStack_10a0,uVar3);
LAB_004289d4:
  if (0 < (int)DAT_00489880) {
    if ((local_a0.fds_bits[DAT_00489880 >> 5] >> (DAT_00489880 & 0x1f) & 1U) != 0) {
      local_a0.fds_bits[DAT_00489880 >> 5] =
           ~(1 << (DAT_00489880 & 0x1f)) & local_a0.fds_bits[DAT_00489880 >> 5];
      uVar3 = com_uart1_read(auStack_10a0,0x1000);
      FUN_00427ea4(auStack_10a0,uVar3,&DAT_004916c0);
      iVar1 = get_forword_mode();
      if (iVar1 == 1) {
        com_usb_write(auStack_10a0,uVar3);
      }
      else {
        iVar1 = get_forword_mode(auStack_10a0);
        if (iVar1 == 2) {
          local_20 = 0xffffff;
          uStack_1c = CONCAT13(0xff,uStack_1c._1_3_);
          uStack_1c = uStack_1c | 0xffff00;
          protocol_user_rcv_data(auStack_10a0,uVar3,0xffffff);
          tiny_protocol_unpack(local_20,uStack_1c);
        }
      }
    }
  }
  return;
}


