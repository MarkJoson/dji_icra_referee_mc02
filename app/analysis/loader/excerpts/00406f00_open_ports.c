/* 00406f00 FUN_00406f00 */

undefined4 FUN_00406f00(void)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = FUN_00406a10(PTR_s__dev_ttyATH0_00406f9c);
  puVar1 = PTR_DAT_00406fa0;
  *(int *)PTR_DAT_00406fa0 = iVar2;
  if (iVar2 < 0) {
    printf(PTR_s_open_usart1_err_00406fb8);
    iVar2 = *(int *)puVar1;
  }
  uVar3 = DAT_00406fa4;
  iVar2 = FUN_00406a30(iVar2,DAT_00406fa4,8,0x4e,1);
  if (iVar2 < 0) {
    printf(PTR_s_setup_usart1_err_00406fb0);
  }
  iVar2 = FUN_00406a10(PTR_s__dev_ttyGS0_00406fa8);
  *(int *)(puVar1 + 4) = iVar2;
  if (iVar2 < 0) {
    printf(PTR_s_open_usb_err_00406fac);
    uVar3 = FUN_00407188();
    *(undefined4 *)(puVar1 + 8) = uVar3;
    return 0;
  }
  iVar2 = FUN_00406a30(iVar2,uVar3,8,0x4e,1);
  if (iVar2 < 0) {
    printf(PTR_s_setup_usb_err_00406fb4);
    uVar3 = FUN_00407188();
    *(undefined4 *)(puVar1 + 8) = uVar3;
    return 0;
  }
  uVar3 = FUN_00407188();
  *(undefined4 *)(puVar1 + 8) = uVar3;
  return 0;
}


