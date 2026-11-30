#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 0043ee10 protocol_broadcast */
/* Renamed: param_1 -> enable, param_2 -> data, param_3 -> len, uVar1 -> rc */

undefined4 protocol_broadcast(char enable,undefined4 data,undefined4 len)

{
  undefined4 rc;
  
  rc = 0;
  if (enable != '\0') {
    if (p_periph_uart1_write_cb == (undefined *)0x0) {
      rc = 0xffffffff;
    }
    else {
      (*(code*)(uintptr_t)p_periph_uart1_write_cb)(data,len);
    }
  }
  return rc;
}


