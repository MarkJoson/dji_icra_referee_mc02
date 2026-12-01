/* 00407188 FUN_00407188 */

undefined4 FUN_00407188(void)

{
  undefined *puVar1;
  undefined *__command;
  int iVar2;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  
  local_18 = socket(2,1,0);
  *(int *)PTR_DAT_00407300 = local_18;
  puVar1 = PTR_DAT_00407304;
  if (local_18 < 0) {
    puts(PTR_s_create_client_socket_failed__0040734c);
    return 0xffffffff;
  }
  *(undefined2 *)PTR_DAT_00407304 = 2;
  *(undefined2 *)(puVar1 + 2) = 60000;
  __command = PTR_s_echo_3407872_>__proc_sys_net_cor_0040730c;
  local_1c = DAT_00407308;
  *(undefined4 *)(puVar1 + 4) = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  *(undefined4 *)(puVar1 + 0xc) = 0;
  local_20 = 1;
  system(__command);
  system(PTR_s_echo_3407872_>__proc_sys_net_cor_00407310);
  system(PTR_s_echo_3407872_>__proc_sys_net_cor_00407314);
  system(PTR_s_echo_3407872_>__proc_sys_net_cor_00407318);
  system(PTR_s_echo__178926_238571_4194304__>___0040731c);
  iVar2 = setsockopt(local_18,0xffff,0x1001,&local_1c,4);
  if (iVar2 == -1) {
    puts(PTR_s_set_socket_SO_SNDBUF_failed__0040733c);
  }
  else {
    iVar2 = setsockopt(local_18,0xffff,0x1002,&local_1c,4);
    if (iVar2 == -1) {
      puts(PTR_s_set_socket_SO_RCVBUF_failed__00407340);
    }
    else {
      iVar2 = setsockopt(local_18,0xffff,4,&local_20,4);
      if (iVar2 == -1) {
        puts(PTR_s_set_socket_SO_REUSEADDR_failed__00407334);
      }
      else {
        iVar2 = setsockopt(local_18,0xffff,0x20,&local_20,4);
        if (iVar2 == -1) {
          puts(PTR_s_set_socket_SO_BROADCAST_failed_00407344);
        }
        else if (-1 < iVar2) {
          iVar2 = bind(*(int *)PTR_DAT_00407300,(sockaddr *)puVar1,0x10);
          puVar1 = PTR_DAT_00407320;
          if (iVar2 < 0) {
            puts(PTR_s_bind_client_socket_failed__00407350);
            return 0xffffffff;
          }
          *(undefined2 *)PTR_DAT_00407320 = 2;
          *(undefined4 *)(puVar1 + 4) = 0;
          *(undefined4 *)(puVar1 + 8) = 0;
          *(undefined4 *)(puVar1 + 0xc) = 0;
          *(undefined2 *)(puVar1 + 2) = 0xf295;
          iVar2 = inet_pton(2,PTR_s_192_168_1_2_00407324,PTR_DAT_00407328);
          puVar1 = PTR_DAT_0040732c;
          if (0 < iVar2) {
            *(undefined2 *)PTR_DAT_0040732c = 2;
            *(undefined4 *)(puVar1 + 4) = 0;
            *(undefined4 *)(puVar1 + 8) = 0;
            *(undefined4 *)(puVar1 + 0xc) = 0;
            *(undefined2 *)(puVar1 + 2) = 0xf30e;
            iVar2 = inet_pton(2,PTR_s_192_168_1_2_00407324,PTR_DAT_00407330);
            if (0 < iVar2) {
              return *(undefined4 *)PTR_DAT_00407300;
            }
          }
          printf(PTR_s_inet_pton_error_for__s_00407348,PTR_s_192_168_1_2_00407324);
          return 0xffffffff;
        }
      }
    }
  }
  puts(PTR_s_set_socket_option_failed__00407338);
  return 0xffffffff;
}


