#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 0043ee10 protocol_broadcast */

undefined4 protocol_broadcast(char param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 != '\0') {
    if (PTR_com_uart1_write_0048a334 == (undefined *)0x0) {
      uVar1 = 0xffffffff;
    }
    else {
      (*(code*)(uintptr_t)PTR_com_uart1_write_0048a334)(param_2,param_3);
    }
  }
  return uVar1;
}


