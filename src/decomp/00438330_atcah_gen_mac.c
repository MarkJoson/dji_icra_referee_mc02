/* 00438330 atcah_gen_mac */

undefined4 atcah_gen_mac(char *param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  ushort uVar4;
  void *__src;
  void *__src_00;
  undefined1 auStack_70 [32];
  unsigned char __pad16[16]; unsigned char __frame[34];
#define local_50 (*( undefined1 * )( __frame + 0 ))
#define local_4f (*( char * )( __frame + 1 ))
#define local_4e (*( undefined1 * )( __frame + 2 ))
#define local_4d (*( undefined1 * )( __frame + 3 ))
#define local_4c (*( undefined1 * )( __frame + 4 ))
#define local_4b (*( undefined1 * )( __frame + 5 ))
#define local_4a (*( undefined1 * )( __frame + 6 ))

  undefined1 auStack_49 [25];
  undefined1 auStack_30 [32];
  
  __src_00 = *(void **)(param_1 + 0xc);
  if ((__src_00 == (void *)0x0) || (__src = *(void **)(param_1 + 0x14), __src == (void *)0x0)) {
    uVar1 = 0xe2;
  }
  else if ((*(uint *)((int)__src + 0x20) & 0x1800000) == 0x800000) {
    memcpy(auStack_70,__src,0x20);
    local_50 = 0x12;
    local_4f = *param_1;
    local_4e = (undefined1)*(undefined2 *)(param_1 + 2);
    local_4d = (undefined1)((ushort)*(undefined2 *)(param_1 + 2) >> 8);
    puVar2 = *(undefined1 **)(param_1 + 8);
    local_4c = puVar2[8];
    local_4b = *puVar2;
    local_4a = puVar2[1];
    memset(auStack_49,0,0x19);
    memcpy(auStack_30,__src_00,0x20);
    atcac_sw_sha2_256(auStack_70,0x60,__src);
    *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) =
         *(ushort *)(*(int_u *)(param_1 + 0x14) + 0x20) | 0x80;
    iVar3 = *(int_u *)(param_1 + 0x14);
    if ((*param_1 == '\x02') && (*(ushort *)(param_1 + 2) < 0x10)) {
      *(ushort *)(iVar3 + 0x20) = *(ushort *)(iVar3 + 0x20) | 0x400;
      iVar3 = *(int_u *)(param_1 + 0x14);
      uVar4 = *(ushort *)(iVar3 + 0x20) & 0xfff | (ushort)(byte)param_1[3] << 0xc;
    }
    else {
      *(ushort *)(iVar3 + 0x20) = *(ushort *)(iVar3 + 0x20) & 0xfbff;
      iVar3 = *(int_u *)(param_1 + 0x14);
      uVar4 = *(ushort *)(iVar3 + 0x20) & 0xfff;
    }
    *(ushort *)(iVar3 + 0x20) = uVar4;
    uVar1 = 0;
  }
  else {
    *(ushort *)((int)__src + 0x20) = *(ushort *)((int)__src + 0x20) & 0xff7f;
    uVar1 = 0xf4;
  }
  return uVar1;
}


