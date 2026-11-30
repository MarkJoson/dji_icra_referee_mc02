/* 0042acb0 FUN_0042acb0 */

void FUN_0042acb0(undefined4 param_1,int param_2)

{
  undefined **ppuVar1;
  undefined4 *__s;
  undefined4 *puVar2;
  undefined **__s_00;
  byte bVar3;
  short extraout_v1;
  char *pcVar4;
  undefined **ppuVar5;
  
  if (((*(byte *)(param_2 + 0x2a) == 0) && (*(char *)(param_2 + 0x28) == '\0')) &&
     (*(char *)(param_2 + 0x29) == '\0')) {
    return;
  }
  ppuVar5 = *(undefined ***)PTR_LOOP_00489d34;
  __s_00 = (undefined **)PTR_LOOP_00489d34;
  while (ppuVar1 = ppuVar5, __s_00 != &PTR_LOOP_00489d34) {
    if (((((uint)__s_00[4] >> 0x10 & 0x1f) == (uint)*(byte *)(param_2 + 0x2a)) &&
        (*(char *)(__s_00 + 4) == *(char *)(param_2 + 0x28))) &&
       (ppuVar5 = __s_00 + 2, ((uint)__s_00[4] >> 0x15 & 7) == (uint)*(byte *)(param_2 + 0x29)))
    goto LAB_0042adc4;
    ppuVar5 = (undefined **)*ppuVar1;
    __s_00 = ppuVar1;
  }
  __s_00 = (undefined **)heap_malloc(0x18);
  if (__s_00 == (undefined **)0x0) {
    pcVar4 = "@@ malloc fail 1\r\n";
  }
  else {
    memset(__s_00,0,0x18);
    bVar3 = *(byte *)(param_2 + 0x2a) & 0x1f;
    *(byte *)((int)__s_00 + 0x11) = *(byte *)((int)__s_00 + 0x11) & 0xe0 | bVar3;
    *(undefined1 *)(__s_00 + 4) = *(undefined1 *)(param_2 + 0x28);
    ppuVar5 = __s_00 + 2;
    *(byte *)((int)__s_00 + 0x11) = bVar3 | *(char *)(param_2 + 0x29) << 5;
    __s_00[2] = (undefined *)ppuVar5;
    __s_00[3] = (undefined *)ppuVar5;
    *(undefined ***)(PTR_LOOP_00489d34 + 4) = __s_00;
    *__s_00 = PTR_LOOP_00489d34;
    __s_00[1] = (undefined *)&PTR_LOOP_00489d34;
    PTR_LOOP_00489d34 = (undefined *)__s_00;
LAB_0042adc4:
    __s = (undefined4 *)heap_malloc(0x10);
    if (__s != (undefined4 *)0x0) {
      memset(__s,0,0x10);
      *(short_u *)(__s + 2) = (short)*(undefined4 *)(param_2 + 0xf);
      get_systemtime_64ms(1);
      *(short_u *)((int)__s + 10) = extraout_v1 - (short)*(undefined4 *)(param_2 + 0x19);
      *(ushort *)(__s + 3) =
           ((ushort)(byte)((uint)*(undefined4 *)(param_2 + 0x21) >> 0x18) |
           (ushort)((uint)*(undefined4 *)(param_2 + 0x21) >> 8) & 0xff00) -
           ((ushort)(byte)((uint)*(undefined4 *)(param_2 + 0x1d) >> 0x18) |
           (ushort)((uint)*(undefined4 *)(param_2 + 0x1d) >> 8) & 0xff00);
      puVar2 = (undefined4 *)ppuVar5[1];
      ppuVar5[1] = (undefined *)__s;
      *__s = ppuVar5;
      __s[1] = puVar2;
      *puVar2 = __s;
      __s_00[5] = __s_00[5] + 1;
      return;
    }
    pcVar4 = "@@ malloc fail 2\r\n";
  }
  debug_log(4,pcVar4);
                    /* WARNING: Subroutine does not return */
  exit(0);
}


