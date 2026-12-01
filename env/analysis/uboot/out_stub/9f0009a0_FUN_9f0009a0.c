/* 9f0009a0 FUN_9f0009a0 */

bool FUN_9f0009a0(int param_1,int param_2,int param_3,undefined4 *param_4)

{
  bool bVar1;
  int iVar2;
  bool bVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint local_50;
  int local_4c;
  int local_44;
  undefined1 auStack_40 [8];
  undefined4 local_38;
  undefined1 auStack_34 [4];
  int local_30;
  uint local_2c;
  
  FUN_9f000904(auStack_40,param_1,5);
  uVar5 = 0;
  bVar1 = true;
  puVar4 = (undefined4 *)0x0;
  local_30 = param_1 + 5;
  local_2c = 8;
  do {
    FUN_9f000904(&local_50,local_30 + uVar5,1);
    if (local_50 >> 0x18 != 0xff) {
      bVar1 = false;
    }
    if ((int)uVar5 < 4) {
      puVar4 = (undefined4 *)((int)puVar4 + ((local_50 >> 0x18) << ((uVar5 & 3) << 3)));
    }
    uVar5 = uVar5 + 1;
  } while (uVar5 != local_2c);
  bVar3 = true;
  if (!bVar1) {
    iVar2 = FUN_9f000bc0(&local_50,auStack_40,5);
    bVar3 = true;
    if (iVar2 == 0) {
      local_44 = FUN_9f000668(((0x300 << (local_50 + local_4c & 0x1f)) + 0x736) * 2);
      if (puVar4 == (undefined4 *)0x0) {
        param_3 = 0;
      }
      else if (param_4 < puVar4) {
        param_3 = 0;
      }
      param_2 = param_2 + -0xd;
      iVar2 = 0;
      if (param_2 != 0) {
        iVar2 = param_1 + 0xd;
      }
      if (((local_44 == 0) || ((param_3 == 0 && (puVar4 != (undefined4 *)0x0)))) ||
         ((iVar2 == 0 && (param_2 != 0)))) {
        FUN_9f0006a4(local_44);
        bVar3 = true;
      }
      else {
        iVar2 = FUN_9f000c34(&local_50,iVar2,param_2,auStack_34,param_3,puVar4,&local_38);
        bVar3 = iVar2 != 0;
        if (!bVar3) {
          *param_4 = local_38;
        }
        FUN_9f0006a4(local_44);
      }
    }
  }
  return bVar3;
}


