/* 00425b40 light_manager_is_off */

uint light_manager_is_off(void)

{
  return DAT_00489868 & 0x800000;
}


