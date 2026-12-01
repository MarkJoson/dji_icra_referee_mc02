/* 00010090 FUN_00010090 */

/* WARNING: Type propagation algorithm not settling */

uint FUN_00010090(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  
  uVar1 = usb_add_config_only(param_1,&DAT_000106c0);
  if (uVar1 == 0) {
    for (uVar3 = 0; uVar1 = 0, uVar3 < DAT_00010734; uVar3 = uVar3 + 1) {
      iVar2 = uVar3 * 4;
      uVar1 = usb_get_function_instance(param_2);
      (&DAT_00010970)[uVar3] = uVar1;
      if (0xfffff000 < uVar1) goto LAB_00010174;
      uVar1 = usb_get_function(uVar1);
      (&DAT_00010960)[uVar3] = uVar1;
      if (0xfffff000 < uVar1) {
LAB_00010168:
        usb_put_function_instance((&DAT_00010970)[uVar3]);
LAB_00010174:
        iVar4 = 0;
        while( true ) {
          uVar3 = uVar3 - 1;
          iVar4 = iVar4 + -4;
          if (uVar3 == 0xffffffff) break;
          puVar5 = (undefined4 *)(iVar4 + iVar2 + 0x10960);
          usb_remove_function(&DAT_000106c0,*puVar5);
          usb_put_function(*puVar5);
          usb_put_function_instance(*(undefined4 *)(iVar4 + iVar2 + 0x10970));
        }
        return uVar1;
      }
      uVar1 = usb_add_function(&DAT_000106c0,uVar1);
      if (uVar1 != 0) {
        usb_put_function((&DAT_00010960)[uVar3]);
        goto LAB_00010168;
      }
    }
  }
  return uVar1;
}


