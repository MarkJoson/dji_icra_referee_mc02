/* 00431e80 key_read */

undefined4 key_read(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined4 local_10;
  
  uVar1 = FUN_00431c40(0,0xb);
  uVar2 = FUN_00431c40(1,0xc);
  uVar3 = FUN_00431c40(2,0xe);
  uVar4 = FUN_00431c40(3,0x10);
  local_10 = CONCAT13(uVar4,CONCAT12(uVar3,CONCAT11(uVar2,uVar1)));
  return local_10;
}


