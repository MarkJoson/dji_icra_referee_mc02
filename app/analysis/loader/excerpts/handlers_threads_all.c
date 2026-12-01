===== 0x405a80 FUN_00405a80

void FUN_00405a80(int param_1,undefined2 param_2)

{
  byte bVar1;
  undefined *puVar2;
  void *__s1;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined1 uVar6;
  uint uVar7;
  uint uVar8;
  uint in_lo;
  uint uStack_48;
  undefined1 uStack_44;
  undefined1 auStack_43 [19];
  uint uStack_30;
  void *pvStack_2c;
  uint uStack_28;
  int iStack_24;
  
  __s1 = (void *)FUN_00407e80();
  pvStack_2c = (void *)(param_1 + 0x112);
  uStack_30 = memcmp(__s1,pvStack_2c,0xc);
  if (uStack_30 != 0) {
    return;
  }
  *PTR_DAT_00405c54 = 3;
  FUN_00408118(3,param_1,param_2);
  bVar1 = *(byte *)(param_1 + 0x11);
  uVar5 = (DAT_00405c58 &
          ((uint)*(byte *)(param_1 + 0x10) << 8 |
          (uint)*(byte *)(param_1 + 0xf) << 0x10 | (uint)*(byte *)(param_1 + 0xe) << 0x18)) >> 8;
  uVar7 = (uint)bVar1 << 0x18 | (uint)*(byte *)(param_1 + 0xe) | uVar5;
  uVar8 = uVar7 | (uint)*(byte *)(param_1 + 0x10) << 0x10;
  uStack_28 = uVar8 * 0x100;
  iStack_24 = uStack_28 + *(int *)(PTR_DAT_00405c5c + 0x14);
  FUN_004066a8(*(undefined2 *)PTR_DAT_00405c60,500);
  if (((uint)(byte)PTR_DAT_00405c54[8] | *(int *)(PTR_DAT_00405c54 + 4) << 8) == uVar8) {
    uVar6 = 0;
    uStack_28 = 0;
    uStack_30 = DAT_00405c68;
  }
  else {
    iVar3 = *(int *)(PTR_DAT_00405c5c + 0x20);
    PTR_DAT_00405c54[1] = (char)uStack_30;
    if (iVar3 == 1) {
      uStack_30 = param_1 + 0x12;
      FUN_0040493c(uStack_30,uStack_30,0x100);
    }
    else {
      uStack_30 = param_1 + 0x12;
    }
    if (uVar8 == *(uint *)(PTR_DAT_00405c5c + 0x18) >> 8) {
      uStack_28 = *(uint *)(PTR_DAT_00405c5c + 0x18) - uStack_28;
      if ((uStack_28 & 3) == 0) {
        uStack_28 = uStack_28 >> 2;
      }
      else {
        uStack_28 = (uStack_28 >> 2) + 1;
      }
    }
    else {
      uStack_28 = 0x40;
    }
    pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_00405c64);
    uStack_30 = FUN_004068bc(iStack_24,uStack_30,uStack_28);
    FUN_00401648();
    FUN_00406a08();
    pthread_mutex_unlock((pthread_mutex_t *)PTR_DAT_00405c64);
    puVar2 = PTR_DAT_00405c54;
    if (uStack_30 == 0) {
      uVar4 = *(uint *)(PTR_DAT_00405c54 + 4) & DAT_00405c68;
      uStack_30 = DAT_00405c68;
      PTR_DAT_00405c54[8] = (char)uVar7;
      *(uint *)(puVar2 + 4) = uVar4 | uVar8 >> 8;
      FUN_004066a8(*(undefined2 *)PTR_DAT_00405c60,500);
      uStack_28 = 0;
    }
    else {
      uStack_30 = DAT_00405c68;
      uStack_28 = 4;
    }
    if (*(ushort *)(PTR_DAT_00405c54 + 3) == 0) {
      trap(7);
    }
    else {
      in_lo = ((uVar8 + 1) * 100) / (uint)*(ushort *)(PTR_DAT_00405c54 + 3);
    }
    uVar6 = *(undefined1 *)(param_1 + 5);
    PTR_DAT_00405c54[2] = (char)in_lo;
    FUN_004069b8(uVar6,*(undefined1 *)(param_1 + 6),in_lo & 0xff);
    uVar6 = (undefined1)uStack_28;
  }
  uVar7 = uVar7 << 0x18 | (uint)bVar1 | (DAT_00405c58 & uVar8) >> 8;
  uStack_48 = CONCAT13(uVar6,uStack_48._1_3_);
  uStack_48 = uStack_48 & uStack_30 | (uVar7 | (uVar5 & 0xff00) << 8) >> 8;
  uStack_44 = (undefined1)uVar7;
  memcpy(auStack_43,pvStack_2c,0xc);
  FUN_00401560(*(undefined1 *)(param_1 + 9),*(byte *)(param_1 + 10) >> 5,
               *(byte *)(param_1 + 10) & 0x1f,*(undefined1 *)(param_1 + 5),
               *(undefined1 *)(param_1 + 6),0x82,&uStack_48,0x11);
  return;
}


===== 0x405c6c FUN_00405c6c

void FUN_00405c6c(int param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined *puVar6;
  undefined *puVar7;
  void *__s1;
  int iVar8;
  undefined *puVar9;
  undefined1 *puVar10;
  uint uVar11;
  undefined1 *puVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined1 uStack_50;
  undefined1 auStack_4f [15];
  void *pvStack_40;
  uint uStack_3c;
  uint uStack_38;
  uint uStack_34;
  uint uStack_30;
  uint uStack_2c;
  uint uStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_14;
  
  uStack_38 = param_2 & 0xffff;
  __s1 = (void *)FUN_00407e80();
  pvStack_40 = (void *)(param_1 + 0x62);
  iVar8 = memcmp(__s1,pvStack_40,0xc);
  if (iVar8 != 0) {
    return;
  }
  FUN_004066a8(*(undefined2 *)PTR_DAT_004061b4,500);
  puVar7 = PTR_DAT_004061c0;
  uVar11 = DAT_004061bc;
  uStack_34 = (uint)(byte)PTR_DAT_004061b8[1];
  if (uStack_34 != 0) {
    return;
  }
  bVar1 = *(byte *)(param_1 + 0x13);
  *(uint *)PTR_DAT_004061c0 =
       (uint)*(byte *)(param_1 + 0x11) << 0x18 | (uint)*(byte *)(param_1 + 0xe) |
       (((uint)*(byte *)(param_1 + 0x10) << 8 |
        (uint)*(byte *)(param_1 + 0xf) << 0x10 | (uint)*(byte *)(param_1 + 0xe) << 0x18) &
       DAT_004061bc) >> 8 | (uint)*(byte *)(param_1 + 0x10) << 0x10;
  bVar2 = *(byte *)(param_1 + 0x17);
  *(uint *)(puVar7 + 4) =
       (uint)*(byte *)(param_1 + 0x15) << 0x18 | (uint)*(byte *)(param_1 + 0x12) |
       (((uint)*(byte *)(param_1 + 0x14) << 8 |
        (uint)bVar1 << 0x10 | (uint)*(byte *)(param_1 + 0x12) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x14) << 0x10;
  bVar1 = *(byte *)(param_1 + 0x1b);
  *(uint *)(puVar7 + 8) =
       (uint)*(byte *)(param_1 + 0x19) << 0x18 | (uint)*(byte *)(param_1 + 0x16) |
       (((uint)*(byte *)(param_1 + 0x18) << 8 |
        (uint)bVar2 << 0x10 | (uint)*(byte *)(param_1 + 0x16) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x18) << 0x10;
  bVar2 = *(byte *)(param_1 + 0x1f);
  bVar3 = *(byte *)(param_1 + 0x1e);
  bVar4 = *(byte *)(param_1 + 0x20);
  *(uint *)(puVar7 + 0xc) =
       (uint)*(byte *)(param_1 + 0x1d) << 0x18 | (uint)*(byte *)(param_1 + 0x1a) |
       (((uint)*(byte *)(param_1 + 0x1c) << 8 |
        (uint)bVar1 << 0x10 | (uint)*(byte *)(param_1 + 0x1a) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x1c) << 0x10;
  bVar1 = *(byte *)(param_1 + 0x23);
  *(uint *)(puVar7 + 0x10) =
       (uint)*(byte *)(param_1 + 0x21) << 0x18 | (uint)bVar3 |
       (((uint)bVar4 << 8 | (uint)bVar2 << 0x10 | (uint)bVar3 << 0x18) & uVar11) >> 8 |
       (uint)bVar4 << 0x10;
  bVar2 = *(byte *)(param_1 + 0x27);
  *(uint *)(puVar7 + 0x14) =
       (uint)*(byte *)(param_1 + 0x25) << 0x18 | (uint)*(byte *)(param_1 + 0x22) |
       (((uint)*(byte *)(param_1 + 0x24) << 8 |
        (uint)bVar1 << 0x10 | (uint)*(byte *)(param_1 + 0x22) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x24) << 0x10;
  *(uint *)(puVar7 + 0x18) =
       (uint)*(byte *)(param_1 + 0x29) << 0x18 | (uint)*(byte *)(param_1 + 0x26) |
       (((uint)*(byte *)(param_1 + 0x28) << 8 |
        (uint)bVar2 << 0x10 | (uint)*(byte *)(param_1 + 0x26) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x28) << 0x10;
  bVar1 = *(byte *)(param_1 + 0x2f);
  *(uint *)(puVar7 + 0x1c) =
       (uint)*(byte *)(param_1 + 0x2d) |
       (uint)*(byte *)(param_1 + 0x2c) << 8 |
       (uint)*(byte *)(param_1 + 0x2b) << 0x10 | (uint)*(byte *)(param_1 + 0x2a) << 0x18;
  bVar2 = *(byte *)(param_1 + 0x33);
  *(uint *)(puVar7 + 0x20) =
       (uint)*(byte *)(param_1 + 0x31) << 0x18 | (uint)*(byte *)(param_1 + 0x2e) |
       (((uint)*(byte *)(param_1 + 0x30) << 8 |
        (uint)bVar1 << 0x10 | (uint)*(byte *)(param_1 + 0x2e) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x30) << 0x10;
  bVar1 = *(byte *)(param_1 + 0x37);
  *(uint *)(puVar7 + 0x24) =
       (uint)*(byte *)(param_1 + 0x35) << 0x18 | (uint)*(byte *)(param_1 + 0x32) |
       (((uint)*(byte *)(param_1 + 0x34) << 8 |
        (uint)bVar2 << 0x10 | (uint)*(byte *)(param_1 + 0x32) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x34) << 0x10;
  bVar2 = *(byte *)(param_1 + 0x3b);
  *(uint *)(puVar7 + 0x28) =
       (uint)*(byte *)(param_1 + 0x39) << 0x18 | (uint)*(byte *)(param_1 + 0x36) |
       (((uint)*(byte *)(param_1 + 0x38) << 8 |
        (uint)bVar1 << 0x10 | (uint)*(byte *)(param_1 + 0x36) << 0x18) & uVar11) >> 8 |
       (uint)*(byte *)(param_1 + 0x38) << 0x10;
  puVar12 = (undefined1 *)(param_1 + 0x3e);
  *(uint *)(puVar7 + 0x2c) =
       (uint)*(byte *)(param_1 + 0x3d) << 0x18 | (uint)*(byte *)(param_1 + 0x3a) |
       (uVar11 & ((uint)*(byte *)(param_1 + 0x3c) << 8 |
                 (uint)bVar2 << 0x10 | (uint)*(byte *)(param_1 + 0x3a) << 0x18)) >> 8 |
       (uint)*(byte *)(param_1 + 0x3c) << 0x10;
  puVar6 = PTR_DAT_004061cc;
  if ((((uint)puVar12 & 3) == 0) &&
     ((undefined *)(param_1 + 0x42) <= PTR_DAT_004061c4 || PTR_DAT_004061c8 <= puVar12)) {
    uVar13 = *(undefined4 *)(param_1 + 0x42);
    uVar15 = *(undefined4 *)(param_1 + 0x46);
    *(undefined4 *)(puVar7 + 0x30) = *(undefined4 *)(param_1 + 0x3e);
    *(undefined4 *)(puVar7 + 0x34) = uVar13;
    uVar13 = *(undefined4 *)(param_1 + 0x4a);
    uVar14 = *(undefined4 *)(param_1 + 0x4e);
    *(undefined4 *)(puVar7 + 0x38) = uVar15;
    *(undefined4 *)(puVar7 + 0x3c) = uVar13;
    *(undefined4 *)(puVar7 + 0x40) = uVar14;
    uVar13 = *(undefined4 *)(param_1 + 0x56);
    uVar14 = *(undefined4 *)(param_1 + 0x5a);
    *(undefined4 *)(puVar7 + 0x44) = *(undefined4 *)(param_1 + 0x52);
    *(undefined4 *)(puVar7 + 0x48) = uVar13;
    *(undefined4 *)(puVar7 + 0x4c) = uVar14;
  }
  else {
    puVar9 = PTR_DAT_004061c4;
    do {
      uVar5 = *puVar12;
      puVar10 = puVar9 + 1;
      puVar12 = puVar12 + 1;
      *puVar9 = uVar5;
      puVar9 = puVar10;
    } while (puVar10 != puVar6);
  }
  uVar5 = *(undefined1 *)(param_1 + 0x61);
  *(ushort *)(puVar7 + 0x50) = *(ushort *)(param_1 + 0x5e) << 8 | *(ushort *)(param_1 + 0x5e) >> 8;
  *(ushort *)(puVar7 + 0x52) = CONCAT11(*(undefined1 *)(param_1 + 0x60),uVar5);
  if ((byte)(puVar7[0x1c] - 1) < 0xfe) {
    uStack_34 = 9;
    goto LAB_00405fca;
  }
  if ((puVar7[0x1d] != '\x01') && (puVar7[0x1d] != -1)) {
    uStack_34 = 9;
    goto LAB_00405fca;
  }
  if ((byte)(puVar7[0x1e] - 1) < 0xfe) {
    uStack_34 = 9;
    goto LAB_00405fca;
  }
  if ((puVar7[0x1f] != '\x01') && (puVar7[0x1f] != -1)) {
    uStack_34 = 9;
    goto LAB_00405fca;
  }
  uStack_3c = FUN_00406850();
  uStack_2c = FUN_00406850(*(undefined4 *)(puVar7 + 8));
  iVar8 = *(int *)(puVar7 + 0x10);
  if (iVar8 == 1) {
    uStack_30 = *(uint *)(PTR_DAT_004061c0 + 8);
    iVar8 = FUN_004063c8();
    uVar11 = FUN_00406850(uStack_30 + *(int *)(iVar8 + 0xc));
    if (*(int *)(PTR_DAT_004061c0 + 0xc) != *(int *)(PTR_DAT_004061c0 + 0x14)) {
LAB_004061a4:
      uStack_34 = 8;
      goto LAB_00405fca;
    }
    if (uStack_2c <= uStack_3c) {
LAB_004060b2:
      if (uStack_3c <= uVar11) goto LAB_0040616c;
    }
  }
  else if (iVar8 == 0) {
    iStack_20 = *(int *)(PTR_DAT_004061c0 + 0x18);
    uVar11 = FUN_00406850(iStack_20 + *(int *)(PTR_DAT_004061c0 + 8));
    if (*(int *)(PTR_DAT_004061c0 + 8) != *(int *)(PTR_DAT_004061c0 + 0x14)) goto LAB_004061a4;
    if ((uStack_2c <= uStack_3c) && (uStack_3c <= uVar11)) goto LAB_0040616c;
  }
  else if (iVar8 == 2) {
    uStack_28 = FUN_00406850(*(undefined4 *)(PTR_DAT_004061c0 + 0x14));
    iStack_14 = *(int *)(PTR_DAT_004061c0 + 0x14);
    uStack_30 = FUN_00406850(*(int *)(PTR_DAT_004061c0 + 0x18) + iStack_14);
    iStack_24 = *(int *)(PTR_DAT_004061c0 + 8);
    iVar8 = FUN_004063c8();
    uVar11 = FUN_00406850(iStack_24 + *(int *)(iVar8 + 0xc));
    if (((uStack_28 & 0xffff) <= uVar11) && (uStack_2c <= (uStack_30 & 0xffff))) {
LAB_0040616c:
      uStack_34 = 6;
      goto LAB_00405fca;
    }
    if ((uStack_28 & 0xffff) <= uStack_3c) {
      uVar11 = uStack_30 & 0xffff;
      goto LAB_004060b2;
    }
  }
  puVar6 = PTR_DAT_004061b8;
  if (PTR_DAT_004061b8[1] == '\0') {
    PTR_DAT_004061b8[1] = 1;
    *puVar6 = 1;
    FUN_00408118(1,param_1,uStack_38);
    pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_004061d0);
    FUN_00406934();
    uStack_38 = FUN_00406854(*(undefined4 *)(puVar7 + 0x14),*(undefined4 *)(puVar7 + 0x18));
    pthread_mutex_unlock((pthread_mutex_t *)PTR_DAT_004061d0);
    puVar6 = PTR_DAT_004061b8;
    if (uStack_38 == 0) {
      uVar11 = *(uint *)(PTR_DAT_004061c0 + 0x18) >> 8 & 0xffff;
      if ((*(uint *)(PTR_DAT_004061c0 + 0x18) & 0xff) == 0) {
        PTR_DAT_004061b8[3] = (char)(uVar11 >> 8);
        puVar6[4] = (char)uVar11;
      }
      else {
        uVar11 = uVar11 + 1 & 0xffff;
        PTR_DAT_004061b8[3] = (char)(uVar11 >> 8);
        puVar6[4] = (char)uVar11;
      }
      puVar6 = PTR_DAT_004061b8;
      *(uint *)(PTR_DAT_004061b8 + 4) = *(uint *)(PTR_DAT_004061b8 + 4) | DAT_004061d4;
      iVar8 = *(int *)(puVar7 + 0x10);
      puVar6[8] = 0xff;
      if (iVar8 == 0) {
        iVar8 = FUN_004063c8();
        *(undefined4 *)(iVar8 + 0xc) = *(undefined4 *)(PTR_DAT_004061c0 + 0x18);
        iVar8 = FUN_004063c8();
        *(undefined1 *)(iVar8 + 10) = 1;
        iVar8 = FUN_004063c8();
        *(undefined4 *)(iVar8 + 4) = 0xffffffff;
        FUN_004063d0();
        uStack_34 = 0;
      }
    }
    else {
      uStack_34 = 4;
    }
  }
LAB_00405fca:
  uStack_50 = (undefined1)uStack_34;
  memcpy(auStack_4f,pvStack_40,0xc);
  iVar8 = 0;
  FUN_00401560(*(undefined1 *)(param_1 + 9),*(byte *)(param_1 + 10) >> 5,
               *(byte *)(param_1 + 10) & 0x1f,*(undefined1 *)(param_1 + 5),
               *(undefined1 *)(param_1 + 6),0x86,&uStack_50,0xd);
  do {
    uVar13 = FUN_0040154c(iVar8);
    iVar8 = iVar8 + 1;
    FUN_00401f6c(uVar13);
  } while (iVar8 != 4);
  return;
}


===== 0x405974 FUN_00405974

void FUN_00405974(int param_1,undefined2 param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined *puVar3;
  void *__s1;
  int iVar4;
  undefined1 uStack_28;
  undefined1 auStack_27 [15];
  void *pvStack_18;
  int iStack_14;
  
  __s1 = (void *)FUN_00407e80();
  pvStack_18 = (void *)(param_1 + 0x1f);
  iVar4 = memcmp(__s1,pvStack_18,0xc);
  puVar3 = PTR_DAT_00405a74;
  if (iVar4 == 0) {
    *PTR_DAT_00405a70 = 4;
    FUN_00408118(4,param_1,param_2);
    FUN_00407fb0(&uStack_28,*(undefined4 *)(puVar3 + 0x14),*(undefined4 *)(puVar3 + 0x18));
    iVar4 = memcmp(&uStack_28,PTR_DAT_00405a78,0x10);
    if (iVar4 == 0) {
      iStack_14 = *(int *)(puVar3 + 0x10);
      if (iStack_14 == 0) {
        iVar4 = FUN_004063c8();
        memcpy((void *)(iVar4 + 0x18),PTR_DAT_00405a78,0x10);
        iVar4 = FUN_004063c8();
        *(undefined4 *)(iVar4 + 4) = *(undefined4 *)(puVar3 + 4);
        iVar4 = FUN_004063c8();
        *(undefined4 *)(iVar4 + 0x10) = *(undefined4 *)(puVar3 + 8);
        iVar4 = FUN_004063c8();
        *(undefined4 *)(iVar4 + 0x14) = *(undefined4 *)(puVar3 + 0xc);
        iVar4 = FUN_004063c8();
        *(char *)(iVar4 + 10) = (char)iStack_14;
        FUN_004063d0();
        uStack_28 = 0;
        iVar4 = 0;
      }
      else {
        uStack_28 = 0;
        iVar4 = 0;
      }
    }
    else {
      *PTR_DAT_00405a70 = 5;
      FUN_00408118(5,0,0);
      uStack_28 = 3;
      iVar4 = 3;
    }
    memcpy(auStack_27,pvStack_18,0xc);
    FUN_00401560(*(undefined1 *)(param_1 + 9),*(byte *)(param_1 + 10) >> 5,
                 *(byte *)(param_1 + 10) & 0x1f,*(undefined1 *)(param_1 + 5),
                 *(undefined1 *)(param_1 + 6),0x83,&uStack_28,0xd);
    if (iVar4 == 0) {
      uVar1 = *(undefined1 *)(param_1 + 5);
      uVar2 = *(undefined1 *)(param_1 + 6);
      PTR_DAT_00405a70[2] = 0xff;
      FUN_004069b8(uVar1,uVar2,0xff);
      FUN_004066a8(*(undefined2 *)PTR_DAT_00405a7c,10);
      return;
    }
  }
  return;
}


===== 0x405880 FUN_00405880

void FUN_00405880(int param_1,uint param_2)

{
  void *__s1;
  int iVar1;
  undefined1 uStack_28;
  undefined1 auStack_27 [15];
  uint uStack_18;
  
  uStack_18 = param_2 & 0xffff;
  __s1 = (void *)FUN_00407e80();
  iVar1 = memcmp(__s1,(void *)(param_1 + 0x16),0xc);
  if (iVar1 != 0) {
    return;
  }
  *PTR_DAT_00405900 = 2;
  FUN_00408118(2,param_1,uStack_18);
  FUN_004066a8(*(undefined2 *)PTR_DAT_00405904,500);
  if (PTR_DAT_00405900[1] == '\0') {
    uStack_28 = 7;
  }
  else {
    uStack_28 = 0;
  }
  memcpy(auStack_27,(void *)(param_1 + 0x16),0xc);
  FUN_00401560(*(undefined1 *)(param_1 + 9),*(byte *)(param_1 + 10) >> 5,
               *(byte *)(param_1 + 10) & 0x1f,*(undefined1 *)(param_1 + 5),
               *(undefined1 *)(param_1 + 6),0x81,&uStack_28,0xd);
  return;
}


===== 0x405908 FUN_00405908

void FUN_00405908(int param_1)

{
  void *__s1;
  int iVar1;
  undefined4 uStack_20;
  undefined1 auStack_1c [16];
  
  PTR_DAT_00405968[1] = 0;
  __s1 = (void *)FUN_00407e80();
  iVar1 = memcmp(__s1,(void *)(param_1 + 0xe),0xc);
  if (iVar1 == 0) {
    FUN_004066a8(*(undefined2 *)PTR_DAT_0040596c,500);
    memcpy(auStack_1c,(void *)(param_1 + 0xe),0xc);
    uStack_20 = DAT_00405970;
    FUN_00401560(*(undefined1 *)(param_1 + 9),*(byte *)(param_1 + 10) >> 5,
                 *(byte *)(param_1 + 10) & 0x1f,*(undefined1 *)(param_1 + 5),
                 *(undefined1 *)(param_1 + 6),0x85,&uStack_20,0x10);
    return;
  }
  return;
}


===== 0x4057b0 FUN_004057b0

void FUN_004057b0(int param_1)

{
  uint uVar1;
  int iVar2;
  byte *pbVar3;
  uint *puVar4;
  uint uVar5;
  int *piVar6;
  void *__src;
  uint uStack_38;
  uint uStack_34;
  undefined1 auStack_30 [12];
  int iStack_24;
  uint uStack_20;
  uint uStack_1c;
  uint uStack_18;
  
  iVar2 = FUN_004063c8();
  uStack_20 = (uint)*(byte *)(iVar2 + 4);
  iVar2 = FUN_004063c8();
  uVar1 = DAT_0040587c;
  uStack_1c = (*(uint *)(iVar2 + 4) & DAT_0040587c) >> 8;
  iVar2 = FUN_004063c8();
  uStack_18 = (*(uint *)(iVar2 + 4) & 0xff00) << 8;
  iVar2 = FUN_004063c8();
  uStack_34 = *(int *)(iVar2 + 4) << 0x18 | uStack_20 | uStack_1c | uStack_18;
  pbVar3 = (byte *)FUN_004063c8();
  uStack_20 = (uint)*pbVar3;
  puVar4 = (uint *)FUN_004063c8();
  uVar5 = *puVar4;
  puVar4 = (uint *)FUN_004063c8();
  uStack_1c = (*puVar4 & 0xff00) << 8;
  piVar6 = (int *)FUN_004063c8();
  uStack_38 = *piVar6 << 0x18 | uStack_20 | (uVar5 & uVar1) >> 8 | uStack_1c;
  FUN_004063c0();
  FUN_004063c0();
  FUN_004063c0();
  iVar2 = FUN_004063c0();
  iStack_24 = (uint)*(byte *)(iVar2 + 8) << 0x18;
  __src = (void *)FUN_00407e80();
  memcpy(auStack_30,__src,0xc);
  FUN_00401560(*(undefined1 *)(param_1 + 9),*(byte *)(param_1 + 10) >> 5,
               *(byte *)(param_1 + 10) & 0x1f,*(undefined1 *)(param_1 + 5),
               *(undefined1 *)(param_1 + 6),0x80,&uStack_38,0x18);
  return;
}


===== 0x406750 FUN_00406750

void FUN_00406750(void)

{
  undefined4 *puVar1;
  int iVar2;
  int aiStack_10 [2];
  
  iVar2 = pthread_setcancelstate(0,aiStack_10);
  if (iVar2 != 0) {
    puts(PTR_s_soft_timer_thread_pthread_setcan_00406798);
  }
  iVar2 = pthread_setcanceltype(1,aiStack_10);
  puVar1 = (undefined4 *)PTR_DAT_00406790;
  if (iVar2 != 0) {
    puts(PTR_s_soft_timer_thread_pthread_setcan_00406794);
    puVar1 = (undefined4 *)PTR_DAT_00406790;
  }
  do {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
    usleep(10000);
  } while( true );
}


===== 0x4065a0 FUN_004065a0

void FUN_004065a0(void)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_004065e0;
  if ((*(short *)(PTR_DAT_004065e0 + 8) != 0) && (*(int *)(PTR_DAT_004065e0 + 0xc) != 0)) {
    *(int *)(PTR_DAT_004065e0 + 0xc) = *(int *)(PTR_DAT_004065e0 + 0xc) + -1;
  }
  if ((*(short *)(puVar1 + 0x10) != 0) && (*(int *)(PTR_DAT_004065e0 + 0x14) != 0)) {
    *(int *)(PTR_DAT_004065e0 + 0x14) = *(int *)(PTR_DAT_004065e0 + 0x14) + -1;
  }
  if ((*(short *)(puVar1 + 0x18) != 0) && (*(int *)(PTR_DAT_004065e0 + 0x1c) != 0)) {
    *(int *)(PTR_DAT_004065e0 + 0x1c) = *(int *)(PTR_DAT_004065e0 + 0x1c) + -1;
  }
  if ((*(short *)(puVar1 + 0x20) != 0) && (*(int *)(PTR_DAT_004065e0 + 0x24) != 0)) {
    *(int *)(PTR_DAT_004065e0 + 0x24) = *(int *)(PTR_DAT_004065e0 + 0x24) + -1;
  }
  return;
}


===== 0x407a10 FUN_00407a10

void FUN_00407a10(void)

{
  int iVar1;
  
  iVar1 = FUN_004085e4();
  if (iVar1 == 0) {
    FUN_004085c0(0);
    FUN_004085d8(1);
    sem_post((sem_t *)PTR_DAT_00407a34);
  }
  return;
}


===== 0x4085a8 FUN_004085a8

void FUN_004085a8(int param_1)

{
  if (param_1 - 1U < 3) {
    FUN_004084b4();
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}


===== 0x40828c FUN_0040828c

void FUN_0040828c(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 auStack_410 [1024];
  int aiStack_10 [2];
  
  iVar2 = pthread_setcancelstate(0,aiStack_10);
  if (iVar2 != 0) {
    puts(PTR_s_monitor_ipc_thread_pthread_setca_004082ec);
  }
  iVar2 = pthread_setcanceltype(1,aiStack_10);
  puVar1 = (undefined4 *)PTR_DAT_004082e4;
  if (iVar2 != 0) {
    puts(PTR_s_monitor_ipc_thread_pthread_setca_004082e8);
    puVar1 = (undefined4 *)PTR_DAT_004082e4;
  }
  do {
    iVar2 = FUN_00407df4(auStack_410,0x400);
    if ((0 < iVar2) && ((code *)*puVar1 != (code *)0x0)) {
      (*(code *)*puVar1)(auStack_410,iVar2,2);
    }
    pthread_testcancel();
  } while( true );
}


===== 0x4082f0 FUN_004082f0

void FUN_004082f0(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int aiStack_18 [3];
  
  iVar3 = pthread_setcancelstate(0,aiStack_18);
  if (iVar3 != 0) {
    puts(PTR_s_monitor_checkapp_thread_pthread__00408384);
  }
  iVar3 = pthread_setcanceltype(1,aiStack_18);
  piVar1 = (int *)PTR_DAT_0040836c;
  piVar2 = (int *)PTR_DAT_00408368;
  if (iVar3 != 0) {
    puts(PTR_s_monitor_checkapp_thread_pthread__00408380);
    piVar1 = (int *)PTR_DAT_0040836c;
    piVar2 = (int *)PTR_DAT_00408368;
  }
  do {
    if ((*piVar2 == 0) && (*piVar1 == 1)) {
      iVar3 = FUN_00407828(PTR_s_wifiapp_00408374);
      if (((iVar3 != 0) && (*(int *)PTR_DAT_00408368 == 0)) && (*(int *)PTR_DAT_0040836c == 1)) {
        system(PTR_s_wifiapp___00408378);
        puts(PTR_s_wifiapp_did_not_execute_0040837c);
      }
    }
    else {
      puts(PTR_s____wifiapp_can_t_be_executed_00408370);
    }
    pthread_testcancel();
    sleep(1);
  } while( true );
}


===== 0x408388 FUN_00408388

void FUN_00408388(void)

{
  int iVar1;
  int aiStack_10 [3];
  
  iVar1 = pthread_setcancelstate(0,aiStack_10);
  if (iVar1 == 0) {
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  else {
    puts(PTR_s_bootloader_com_port_thread_pthre_004083c8);
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  if (iVar1 != 0) {
    puts(PTR_s_bootloader_com_port_thread_pthre_004083cc);
  }
  do {
    FUN_00406fdc();
    pthread_testcancel();
  } while( true );
}


===== 0x4083d0 FUN_004083d0

void FUN_004083d0(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *__sem;
  int iVar3;
  int aiStack_18 [3];
  
  iVar3 = pthread_setcancelstate(0,aiStack_18);
  if (iVar3 != 0) {
    puts(PTR_s_bootloader_runapp_thread_pthread_00408464);
  }
  iVar3 = pthread_setcanceltype(1,aiStack_18);
  if (iVar3 != 0) {
    puts(PTR_s_bootloader_runapp_thread_pthread_00408460);
  }
  usleep(50000);
  puVar2 = PTR_DAT_00408450;
  puVar1 = PTR_DAT_0040844c;
  do {
    if (*(int *)puVar1 == 1) {
      iVar3 = FUN_00407930();
      __sem = PTR_DAT_0040845c;
      if (iVar3 == 0) {
        if (*(int *)PTR_DAT_0040844c == 1) {
          *(undefined4 *)puVar2 = 0;
          sem_post((sem_t *)__sem);
        }
        else {
          puts(PTR_s____update_state_had_changed_2__00408458);
        }
      }
    }
    else {
      puts(PTR_s____update_state_had_changed_1__00408454);
    }
    pthread_testcancel();
    sleep(1);
  } while( true );
}


===== 0x408468 FUN_00408468

void FUN_00408468(void)

{
  int iVar1;
  int aiStack_10 [3];
  
  iVar1 = pthread_setcancelstate(0,aiStack_10);
  if (iVar1 == 0) {
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  else {
    puts(PTR_s_rmdeamon_unpack_thread_pthread_s_004084ac);
    iVar1 = pthread_setcanceltype(1,aiStack_10);
  }
  if (iVar1 != 0) {
    puts(PTR_s_rmdeamon_unpack_thread_pthread_s_004084b0);
  }
  do {
    FUN_004016a8();
    usleep(500);
  } while( true );
}


INFO  REPORT: Save succeeded for processed file: /rm_deamon (HeadlessAnalyzer)  
