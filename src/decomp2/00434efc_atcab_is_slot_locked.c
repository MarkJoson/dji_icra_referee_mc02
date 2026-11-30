/* 00434efc atcab_is_slot_locked */

int atcab_is_slot_locked(uint param_1,byte *param_2)

{
  int iVar1;
  undefined1 local_18;
  undefined1 local_17;
  
  iVar1 = 0xe2;
  if (((param_1 & 0xff) < 0x10) && (param_2 != (byte *)0x0)) {
    iVar1 = FUN_00434d24(0,0,2,6,&local_18,4);
    if (iVar1 == 0) {
      *param_2 = (byte)((int)(uint)CONCAT11(local_17,local_18) >> (param_1 & 0x1f)) & 1 ^ 1;
    }
  }
  return iVar1;
}


