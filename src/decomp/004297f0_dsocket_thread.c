/* 004297f0 dsocket_thread */

void dsocket_thread(void)

{
  undefined4 *puVar1;
  uint uVar2;
  ssize_t sVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  undefined1 auStack_2a8 [512];
  unsigned char __pad16[16]; unsigned char __frame[47];
#define local_a8 (*( fd_set * )( __frame + 0 ))
  puVar1 = &DAT_00491744;
  do {
    *puVar1 = 0xffffffff;
    puVar1 = puVar1 + 1;
  } while (puVar1 != &DAT_0049176c);
  DAT_0049176c = serv_listen("/tmp/rm_domain_socket",10);
  if ((int)DAT_0049176c < 0) {
    iVar5 = 0;
  }
  else {
    uVar2 = 0;
LAB_00429934:
    for (; uVar2 < 0x20; uVar2 = uVar2 + 1) {
      local_a8.fds_bits[uVar2] = 0;
    }
    local_a8.fds_bits[DAT_0049176c >> 5] =
         local_a8.fds_bits[DAT_0049176c >> 5] | 1 << (DAT_0049176c & 0x1f);
    puVar6 = (uint *)&DAT_00491744;
    uVar2 = DAT_0049176c;
    do {
      uVar4 = *puVar6;
      if ((uVar4 != 0xffffffff) &&
         (local_a8.fds_bits[uVar4 >> 5] = local_a8.fds_bits[uVar4 >> 5] | 1 << (uVar4 & 0x1f),
         (int)uVar2 < (int)uVar4)) {
        uVar2 = uVar4;
      }
      puVar6 = puVar6 + 1;
    } while (puVar6 != &DAT_0049176c);
    iVar5 = select(uVar2 + 1,&local_a8,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
    if (iVar5 != -1) {
      iVar5 = DAT_00491744;
      if (((local_a8.fds_bits[DAT_0049176c >> 5] >> (DAT_0049176c & 0x1f) & 1U) != 0) &&
         (iVar5 = serv_accept(DAT_0049176c,auStack_2a8), iVar5 == -1)) {
        perror("accept fail, error:%s");
        iVar5 = DAT_00491744;
      }
      DAT_00491744 = iVar5;
      puVar6 = (uint *)&DAT_00491744;
      iVar5 = 0;
      do {
        uVar2 = *puVar6;
        if ((0 < (int)uVar2) && ((local_a8.fds_bits[uVar2 >> 5] >> (uVar2 & 0x1f) & 1U) != 0)) {
          while (sVar3 = read(*puVar6,auStack_2a8,0x200), 0 < sVar3) {
            if (DAT_00491740 != (code *)0x0) {
              (*DAT_00491740)(auStack_2a8,sVar3);
            }
          }
          if (sVar3 != 0) {
            perror("receive data failed");
            close((&DAT_00491744)[iVar5]);
            uVar2 = 0;
            goto LAB_00429934;
          }
        }
        iVar5 = iVar5 + 1;
        puVar6 = puVar6 + 1;
      } while (iVar5 != 10);
      uVar2 = 0;
      goto LAB_00429934;
    }
    perror("select error:%s.");
    iVar5 = -1;
  }
                    /* WARNING: Subroutine does not return */
  exit(iVar5);
}


