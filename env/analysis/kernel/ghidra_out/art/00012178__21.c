/* 00012178 _21 */

undefined4 _21(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  iVar1 = param_1 * 0x9c;
  if ((&DAT_00013744)[param_1 * 0x27] == -1) {
    printk("DK::get_client_info:Invalid client \n");
    return 0xffffffff;
  }
  uVar4 = 0;
  *param_2 = (&DAT_00013768)[param_1 * 0x27];
  param_2[1] = (&DAT_00013798)[param_1 * 0x27];
  puVar2 = param_2;
  puVar3 = &DAT_00013720 + param_1 * 0x27;
  while( true ) {
    if ((uint)(&DAT_000137b0)[param_1 * 0x27] <= uVar4) break;
    uVar4 = uVar4 + 1;
    puVar2[5] = puVar3[0x12];
    puVar2[0xb] = puVar3[0x1e];
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
  }
  param_2[0x11] = (&DAT_000137b0)[param_1 * 0x27];
  param_2[2] = *(undefined4 *)(&DAT_00013730 + iVar1);
  param_2[3] = *(undefined4 *)(&DAT_00013738 + iVar1);
  param_2[4] = (&DAT_0001373c)[param_1 * 0x27];
  param_2[0x12] = *(undefined4 *)(&DAT_000137b4 + iVar1);
  param_2[0x13] = *(undefined4 *)(&DAT_000137b8 + iVar1);
  return 0;
}


