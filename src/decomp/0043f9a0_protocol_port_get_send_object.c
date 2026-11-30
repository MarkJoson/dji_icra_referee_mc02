extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043f9a0 protocol_port_get_send_object */

undefined4 protocol_port_get_send_object(undefined4 param_1,int_u *param_2,void *param_3,char param_4)

{
  int iVar1;
  
  if (((param_4 == '\0') || (iVar1 = protocol_port_get_send_object_from_dynamic(), iVar1 != 0)) &&
     (iVar1 = protocol_port_get_send_object_from_static(param_1,param_2,param_3), iVar1 != 0)) {
    if (param_2 != (int_u *)0x0) {
      if (!rm_quiet) dbgv("gso_idx",DAT_018935f0); if (!rm_quiet) dbgv("gso_obj",*(byte *)(DAT_018935f8 + DAT_018935f0 * 0x18 + -0xe));
      *param_2 = DAT_018935f4 + (uint)*(byte *)(DAT_018935f8 + DAT_018935f0 * 0x18 + -0xe) * 0x68;
    }
    if (param_3 != (void *)0x0) {
      memcpy(param_3,(void *)(DAT_018935f8 + DAT_018935f0 * 0x18 + -0xe),7);
    }
  }
  return 0;
}


