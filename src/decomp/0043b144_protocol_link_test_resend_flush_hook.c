/* 0043b144 protocol_link_test_resend_flush_hook */

void protocol_link_test_resend_flush_hook(int param_1)

{
  int iVar1;
  undefined **ppuVar2;
  undefined **ppuVar3;
  
  iVar1 = *(int_u *)(param_1 + 8);
  if (*(short_u *)(iVar1 + 0xd) == 0x104) {
    *(undefined1 *)(iVar1 + 0xf) = *(undefined1 *)(param_1 + 0x11);
    return;
  }
  if (*(short_u *)(iVar1 + 0xd) == 0x103) {
    ppuVar2 = (undefined **)PTR_LOOP_0048a320;
    ppuVar3 = *(undefined ***)PTR_LOOP_0048a320;
    while (ppuVar2 != &PTR_LOOP_0048a320) {
      if (ppuVar2[2] == *(undefined **)(iVar1 + 0x18)) {
        ppuVar2[10] = ppuVar2[10] + 1;
      }
      ppuVar2 = ppuVar3;
      ppuVar3 = (undefined **)*ppuVar3;
    }
  }
  return;
}


