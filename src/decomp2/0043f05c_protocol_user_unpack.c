/* 0043f05c protocol_user_unpack */

undefined4 protocol_user_unpack(int param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  if (param_1 == 0) {
    puVar2 = &DAT_01893578;
    do {
      puVar1 = (undefined4 *)*puVar2;
      puVar3 = *(undefined4 **)*puVar2;
      while (puVar1 != puVar2) {
        protocol_extract();
        puVar1 = puVar3;
        puVar3 = (undefined4 *)*puVar3;
      }
      puVar2 = puVar2 + 2;
    } while (puVar2 != (undefined4 *)0x18935b8);
  }
  else {
    protocol_extract();
  }
  return 0;
}


