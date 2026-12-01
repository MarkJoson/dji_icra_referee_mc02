/* 00012504 _8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 *
_8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
  undefined4 param_6,undefined4 param_7)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)kmem_cache_alloc(_DAT_00014070,0xd0);
  if (puVar1 == (undefined4 *)0x0) {
    printk("DK:: Unable to allocate memory in createEvent()!\n");
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1[4] = param_1;
    puVar1[5] = param_2;
    puVar1[8] = param_5;
    puVar1[6] = param_3;
    puVar1[7] = param_4;
    puVar1[2] = param_6;
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    puVar1[0xe] = 0;
    puVar1[3] = param_7;
  }
  return puVar1;
}


