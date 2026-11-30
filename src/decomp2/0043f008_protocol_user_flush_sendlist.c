/* 0043f008 protocol_user_flush_sendlist */

undefined4 protocol_user_flush_sendlist(void)

{
  undefined4 *puVar1;
  int iVar3;
  int iVar2;
  
  puVar1 = &DAT_01893238;
  iVar3 = 0;
  do {
    iVar2 = iVar3 + 0x68;
    protocol_flush_list(puVar1);
    puVar1 = (undefined4 *)(&DAT_018932a0 + iVar3);
    iVar3 = iVar2;
  } while (iVar2 != 0x340);
  return 0;
}


