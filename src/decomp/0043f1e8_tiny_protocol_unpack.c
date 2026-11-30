/* 0043f1e8 tiny_protocol_unpack */

undefined4 tiny_protocol_unpack(uint param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  uint local_res0;
  undefined4 local_res4;
  
  puVar2 = (undefined4 *)(&DAT_01893578)[(param_1 >> 0x18) * 2];
  local_res0 = param_1;
  local_res4 = param_2;
  while( true ) {
    if (puVar2 == &DAT_01893578 + (param_1 >> 0x18) * 2) {
      return 0x17;
    }
    iVar1 = memcmp((void *)((int)puVar2 + 0x41),&local_res0,7);
    if (iVar1 == 0) break;
    if ((*(int_u *)((int)puVar2 + 0x42) == 0) && (*(short_u *)((int)puVar2 + 0x46) == 0)) {
      memcpy((void *)((int)puVar2 + 0x41),&local_res0,7);
      break;
    }
    puVar2 = (undefined4 *)*puVar2;
  }
  tiny_protocol_extract(puVar2);
  return 0;
}


