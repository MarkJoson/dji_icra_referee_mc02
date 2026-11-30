extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043ee68 protocol_user_init */

undefined4 protocol_user_init(void)

{
  int_u *__s;
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  char *__src;
  int_u *piVar5;
  undefined4 *__s_00;
  int iVar6;
  
  __src = s_PERIPH_UART1_0048a342;
  puVar4 = &DAT_01893240;
  piVar5 = &DAT_01893578;
  do {
    __s_00 = puVar4 + -2;
    memset(__s_00,0,0x68);
    *(char *)(puVar4 + 4) = (char)*(undefined4 *)(__src + -0x12);
    puVar4[2] = *(undefined4 *)(__src + -0xe);
    strcpy((char *)(puVar4 + 0xb),__src);
    pthread_mutex_init((pthread_mutex_t *)(puVar4 + 5),(pthread_mutexattr_t *)0x0);
    puVar4[-2] = __s_00;
    puVar4[-1] = __s_00;
    *puVar4 = puVar4;
    puVar4[1] = puVar4;
    *piVar5 = (int)piVar5;
    piVar5[1] = (int)piVar5;
    for (iVar6 = 0; iVar6 < (int)(uint)*(ushort *)(__src + -2); iVar6 = iVar6 + 1) {
      __s = (int_u *)heap_malloc(0x5c);
      uVar1 = heap_malloc(*(undefined4 *)(__src + -6));
      memset(__s,0,0x5c);
      *(char *)((int)__s + 0x41) = (char)*(undefined4 *)(__src + -0x12);
      strncpy((char *)((int)__s + 0x49),__src,0x10);
      fifo_s_init(__s + 2,uVar1,*(undefined4 *)(__src + -6));
      iVar2 = *piVar5;
      *(int_u **)(iVar2 + 4) = __s;
      *__s = iVar2;
      __s[1] = (int)piVar5;
      *piVar5 = (int)__s;
    }
    __src = __src + 0x44;
    puVar4 = puVar4 + 0x1a;
    piVar5 = piVar5 + 2;
  } while (__src != (char *)((int)&usb_state + 2));
  if (!rm_quiet) dbgv("pu@router",(unsigned)DAT_01893604);
  protocol_router_init(&DAT_0047422c,0x10,&DAT_01893238);
  if (!rm_quiet) dbgv("pu@router+",(unsigned)DAT_01893604);
  uVar1 = sysparam_get_robottype();
  uVar3 = sysparam_get_robotid();
  protocol_local_init(uVar1,uVar3,1,0,0);
  if (!rm_quiet) dbgv("pu@enc",(unsigned)DAT_01893604);
  protocol_encrypt_init();
  if (!rm_quiet) dbgv("pu@enc+",(unsigned)DAT_01893604);
  return 0;
}


