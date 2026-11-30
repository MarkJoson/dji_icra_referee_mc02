/* 004429fc module_state_errno_get_str */

undefined * module_state_errno_get_str(uint param_1)

{
  if (DAT_0048a570 == -1) {
    module_state_errno_init();
    return (undefined *)0x0;
  }
  return &DAT_01893761 + (param_1 & 0xff) * 0x41;
}


