/* 00407ce4 FUN_00407ce4 */

undefined4 FUN_00407ce4(void)

{
  undefined *puVar1;
  undefined *__addr;
  undefined *__dest;
  undefined *__src;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = socket(1,1,0);
  puVar1 = PTR_DAT_00407d70;
  *(int *)PTR_DAT_00407d70 = iVar2;
  if (-1 < iVar2) {
    iVar2 = socket(1,1,0);
    *(int *)PTR_DAT_00407d74 = iVar2;
    __src = PTR_s__tmp_rm_deamon_server_00407d80;
    __dest = PTR_DAT_00407d7c;
    __addr = PTR_DAT_00407d78;
    if (-1 < iVar2) {
      *(undefined2 *)PTR_DAT_00407d78 = 1;
      strncpy(__dest,__src,0x6b);
      *(undefined2 *)PTR_DAT_00407d84 = 1;
      strncpy(PTR_DAT_00407d8c,PTR_s__tmp_rm_deamon_client_00407d88,0x6b);
      unlink(PTR_s__tmp_rm_deamon_server_00407d80);
      iVar2 = bind(*(int *)puVar1,(sockaddr *)__addr,0x6e);
      uVar3 = 0;
      if (iVar2 == -1) {
        perror(PTR_s_cannot_bind_server_socket_00407d94);
        close(*(int *)puVar1);
        unlink(PTR_s__tmp_rm_deamon_server_00407d80);
        uVar3 = 0xffffffff;
      }
      return uVar3;
    }
  }
  perror(PTR_s_cannot_create_communication_sock_00407d90);
  return 1;
}


