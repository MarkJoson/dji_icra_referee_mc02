/* 9f0007f0 FUN_9f0007f0 */

void FUN_9f0007f0(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined *puVar2;
  int in_k0;
  int local_50 [3];
  undefined4 local_44;
  code *local_40;
  undefined4 local_10 [2];
  
  *(int *)(PTR_DAT_9f002fc0 + 0x3044) = param_2;
  iVar1 = param_2 + -0x80000;
  *(int *)(PTR_DAT_9f002fc0 + 0x3048) = iVar1;
  *(int *)(PTR_DAT_9f002fc0 + 0x3040) = iVar1;
  FUN_9f0008e0(iVar1,0,0x80000);
  puVar2 = PTR_DAT_9f002ff0 + ((int)&DAT_9f000000 - param_2);
  FUN_9f000930(local_50,puVar2,0x40);
  if (local_50[0] == 0x27051956) {
    local_10[0] = 0;
    iVar1 = FUN_9f0009a0(puVar2 + 0x40,local_44,local_40,local_10);
    if (iVar1 == 0) {
      (*local_40)(*(undefined4 *)(in_k0 + 0x10));
      FUN_9f0006ac();
    }
  }
  return;
}


