/* 0042df98 armor_acq_id */

void armor_acq_id(undefined4 param_1,int param_2)

{
  byte bVar1;
  bool bVar2;
  undefined **ppuVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  undefined4 *puVar7;
  ushort uVar8;
  undefined **ppuVar9;
  uint uVar10;
  undefined **ppuVar11;
  uint uVar12;
  undefined *__s1;
  undefined1 auStack_38 [8];
  undefined1 auStack_30 [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_2c (*( byte * )( __frame + 0 ))
  uVar4 = *(uint *)(param_2 + 0x13);
  bVar1 = *(byte *)(param_2 + 0x17);
  uVar10 = uVar4 << 0x18 | (uVar4 & 0xff00) << 8;
  bVar2 = true;
  ppuVar3 = *(undefined ***)PTR_LOOP_00489d40;
  ppuVar11 = (undefined **)PTR_LOOP_00489d40;
  do {
    ppuVar9 = ppuVar3;
    uVar8 = (ushort)(uVar10 >> 0x12);
    if (ppuVar11 == &PTR_LOOP_00489d40) {
      if ((bVar2) && (puVar7 = (undefined4 *)heap_malloc(0x18), puVar7 != (undefined4 *)0x0)) {
        memcpy(puVar7 + 2,(void *)(param_2 + 0x18),8);
        *(ushort *)(puVar7 + 5) = uVar8;
        *(undefined4 **)(PTR_LOOP_00489d40 + 4) = puVar7;
        *puVar7 = PTR_LOOP_00489d40;
        puVar7[1] = &PTR_LOOP_00489d40;
        PTR_LOOP_00489d40 = (undefined *)puVar7;
      }
      return;
    }
    if ((uint)*(ushort *)(ppuVar11 + 5) == uVar10 >> 0x12) {
      if (uVar4 >> 0x18 == 0) {
        iVar5 = memcmp((void *)(param_2 + 0x18),ppuVar11 + 2,(uint)bVar1);
        bVar2 = (bool)(bVar2 & iVar5 != 0);
      }
      else if (uVar4 >> 0x18 == 1) {
        memcpy(auStack_38,ppuVar11 + 2,8);
        memcpy(auStack_30,(void *)(param_2 + 0x18),(uint)bVar1);
        uVar6 = get_crc8(auStack_38,0xc,0x77);
        bVar2 = false;
        if (local_2c == uVar6) {
          uVar12 = (uint)DAT_00491ec0;
          __s1 = &DAT_00491ec2;
          for (uVar6 = 0; (int)uVar6 < (int)uVar12; uVar6 = uVar6 + 1) {
            iVar5 = memcmp(__s1,auStack_38,0xc);
            __s1 = __s1 + 0xe;
            if (iVar5 == 0) {
              return;
            }
          }
          bVar2 = false;
          if ((uVar6 == uVar12) && (uVar6 < 10)) {
            memcpy(&DAT_00491ec2 + uVar6 * 0xe,auStack_38,0xc);
            DAT_00491ec0 = (char)uVar6 + 1;
            (&DAT_00491ece)[uVar6 * 7] = uVar8;
            FUN_0042df74(auStack_38);
          }
        }
      }
    }
    ppuVar3 = (undefined **)*ppuVar9;
    ppuVar11 = ppuVar9;
  } while( true );
}


