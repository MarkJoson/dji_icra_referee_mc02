extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043f7b0 protocol_port_get_send_object_from_static */

undefined4 protocol_port_get_send_object_from_static(uint param_1,int_u *param_2,void *param_3)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(byte)(&DAT_01893608)[param_1 >> 0x18];
  if (!rm_quiet) dbgv("stat_key",param_1 >> 0x18); if (!rm_quiet) dbgv("stat_idx",uVar2);
  uVar1 = 0x20;
  if (uVar2 != 0xff) {
    if (param_2 != (int_u *)0x0) {
      if (!rm_quiet) dbgv("stat_ob",*(byte *)(DAT_018935f8 + uVar2 * 0x18 + 10));
      *param_2 = DAT_018935f4 + (uint)*(byte *)(DAT_018935f8 + uVar2 * 0x18 + 10) * 0x68;
      if (!rm_quiet) dbgv("stat_res",(unsigned)*param_2);
    }
    if (param_3 != (void *)0x0) {
      memcpy(param_3,(void *)(DAT_018935f8 + uVar2 * 0x18 + 10),7);
    }
    uVar1 = 0;
  }
  return uVar1;
}


