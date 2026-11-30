/* 00438910 atcah_derive_key_mac */

undefined4 atcah_derive_key_mac(byte *param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int iVar5;
  undefined1 auStack_40 [32];
  undefined1 local_20;
  byte local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_1a;
  
  if ((*(void **)(param_1 + 8) == (void *)0x0) || (iVar5 = *(int *)(param_1 + 0xc), iVar5 == 0)) {
    uVar3 = 0xe2;
  }
  else {
    bVar1 = *param_1;
    uVar3 = 0xe2;
    if ((bVar1 & 0xfb) == 0) {
      uVar2 = *(ushort *)(param_1 + 2);
      if (uVar2 < 0x10) {
        memcpy(auStack_40,*(void **)(param_1 + 8),0x20);
        local_20 = 0x1c;
        puVar4 = *(undefined1 **)(param_1 + 4);
        local_1e = (undefined1)uVar2;
        local_1d = 0;
        local_1c = puVar4[8];
        local_1b = *puVar4;
        local_1a = puVar4[1];
        local_1f = bVar1;
        atcac_sw_sha2_256(auStack_40,0x27,iVar5);
        uVar3 = 0;
      }
    }
  }
  return uVar3;
}


