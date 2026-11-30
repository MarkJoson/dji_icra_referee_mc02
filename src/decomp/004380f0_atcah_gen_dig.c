/* 004380f0 atcah_gen_dig */

undefined4 atcah_gen_dig(byte *param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  ushort uVar4;
  void *__src;
  undefined1 *puVar5;
  void *pvVar6;
  undefined1 auStack_78 [32];
  unsigned char __pad16[16]; unsigned char __frame[37];
#define local_58 (*( undefined1 * )( __frame + 0 ))
#define local_57 (*( byte * )( __frame + 1 ))
#define local_56 (*( undefined1 * )( __frame + 2 ))
#define local_55 (*( undefined1 * )( __frame + 3 ))
#define local_54 (*( undefined1 * )( __frame + 4 ))
#define local_53 (*( undefined1 * )( __frame + 5 ))
#define local_52 (*( undefined1 * )( __frame + 6 ))

  undefined1 auStack_51 [25];
  undefined1 auStack_38 [36];
  
  puVar5 = *(undefined1 **)(param_1 + 8);
  if ((puVar5 == (undefined1 *)0x0) || (pvVar6 = *(void **)(param_1 + 0x14), pvVar6 == (void *)0x0))
  {
LAB_00438310:
    uVar3 = 0xe2;
  }
  else {
    bVar1 = *param_1;
    if (bVar1 == 3) {
LAB_00438160:
      if (*(void **)(param_1 + 0x10) == (void *)0x0) goto LAB_00438310;
      if (5 < bVar1) {
        return 0xe2;
      }
      if ((bVar1 != 3) || (-1 < *(short_u *)(param_1 + 2))) goto LAB_004381ac;
      memcpy(auStack_78,*(void **)(param_1 + 0x10),0x20);
LAB_004381f0:
      local_58 = 0x15;
      local_56 = (undefined1)*(undefined2 *)(param_1 + 2);
      local_55 = (undefined1)((ushort)*(undefined2 *)(param_1 + 2) >> 8);
      local_57 = bVar1;
    }
    else {
      if (*(int_u *)(param_1 + 0xc) == 0) goto LAB_00438310;
      if (bVar1 == 2) {
        if (param_1[4] != 0) goto LAB_00438160;
      }
      else if (5 < bVar1) {
        return 0xe2;
      }
LAB_004381ac:
      memcpy(auStack_78,*(void **)(param_1 + 0xc),0x20);
      if ((bVar1 != 2) || (param_1[4] == 0)) goto LAB_004381f0;
      memcpy(&local_58,*(void **)(param_1 + 0x10),4);
    }
    local_54 = puVar5[8];
    local_53 = *puVar5;
    local_52 = puVar5[1];
    memset(auStack_51,0,0x19);
    if ((bVar1 == 3) && (-1 < *(short_u *)(param_1 + 2))) {
      __src = *(void **)(param_1 + 0x10);
    }
    else {
      __src = pvVar6;
    }
    memcpy(auStack_38,__src,0x20);
    atcac_sw_sha2_256(auStack_78,0x60,pvVar6);
    *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) =
         *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) | 0x80;
    iVar2 = *(int_u *)(param_1 + 0x14);
    if ((*param_1 == 2) && (*(ushort *)(param_1 + 2) < 0x10)) {
      *(ushort *)(iVar2 + 0x20) = *(ushort *)(iVar2 + 0x20) | 0x400;
      iVar2 = *(int_u *)(param_1 + 0x14);
      uVar4 = *(ushort *)(iVar2 + 0x20) & 0xfff | (ushort)param_1[3] << 0xc;
    }
    else {
      *(ushort *)(iVar2 + 0x20) = *(ushort *)(iVar2 + 0x20) & 0xfbff;
      iVar2 = *(int_u *)(param_1 + 0x14);
      uVar4 = *(ushort *)(iVar2 + 0x20) & 0xfff;
    }
    *(ushort *)(iVar2 + 0x20) = uVar4;
    uVar3 = 0;
  }
  return uVar3;
}


