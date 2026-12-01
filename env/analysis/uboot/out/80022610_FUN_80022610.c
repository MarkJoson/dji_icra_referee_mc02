/* 80022610 FUN_80022610 */

undefined1 * FUN_80022610(undefined1 *param_1,undefined1 param_2,int param_3)

{
  undefined1 *puVar1;
  
  puVar1 = param_1;
  while (puVar1 != param_1 + param_3) {
    *puVar1 = param_2;
    puVar1 = puVar1 + 1;
  }
  return param_1;
}


