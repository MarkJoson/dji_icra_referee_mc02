/* 00438c30 atcah_config_to_sign_internal */

undefined4 atcah_config_to_sign_internal(int param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  
  if (((param_1 == 0) || (param_2 == 0)) || (iVar1 = *(int_u *)(param_1 + 0x10), iVar1 == 0)) {
    return 0xe2;
  }
  puVar2 = (undefined1 *)(param_2 + ((*(uint *)(iVar1 + 0x20) >> 0x1c) + 10) * 2);
  *(ushort *)(param_1 + 4) = CONCAT11(puVar2[1],*puVar2);
  puVar2 = (undefined1 *)(param_2 + ((*(uint *)(iVar1 + 0x20) >> 0x1c) + 0x30) * 2);
  *(ushort *)(param_1 + 6) = CONCAT11(puVar2[1],*puVar2);
  *(undefined1 *)(param_1 + 8) = 0;
  *(undefined1 *)(param_1 + 9) = 0;
  *(byte *)(param_1 + 10) =
       (byte)((int)(uint)CONCAT11(*(undefined1 *)(param_2 + 0x59),*(undefined1 *)(param_2 + 0x58))
             >> (*(uint *)(iVar1 + 0x20) >> 0x1c)) & 1 ^ 1;
  return 0;
}


