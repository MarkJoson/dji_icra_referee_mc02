/* 000116ac _22 */

undefined4 * _22(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = &DAT_00013720 + param_1 * 0x27;
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    puVar1 = (undefined4 *)0x0;
  }
  return puVar1;
}


