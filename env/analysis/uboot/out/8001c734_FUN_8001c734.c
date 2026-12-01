/* 8001c734 FUN_8001c734 */

void FUN_8001c734(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int in_k0;
  
  FUN_8001f850();
  FUN_8001f308(0);
  FUN_8001f694(0,0,DAT_8002abb4 + -0x6b94);
  FUN_8001f21c();
  FUN_8001afc4();
  iVar3 = DAT_8002abbc;
  iVar1 = FUN_800134dc(DAT_8002abbc + 0x6c34);
  if (iVar1 == 0) {
    FUN_80013484(iVar3 + 0x6c34,DAT_8002abb4 + -0x6b84);
  }
  iVar1 = FUN_800134dc(iVar3 + 0x6c34);
  iVar2 = FUN_800206a0();
  iVar3 = DAT_8002abb4;
  if (iVar2 == 0) goto LAB_8001c9fc;
  if ((*(uint *)(in_k0 + 4) & 4) != 0) {
    FUN_80017510(1,DAT_8002abb4 + -0x7068);
    FUN_80017510(2,iVar3 + -0x7068);
  }
  *(uint *)(in_k0 + 4) = *(uint *)(in_k0 + 4) & 0xfffffffb;
  iVar3 = DAT_8002abb4;
  iVar2 = FUN_800134dc(DAT_8002abb4 + -0x6b08);
  if (iVar2 == 0) {
    if (*(int *)(in_k0 + 0x1c) != 0) {
      *(undefined4 *)(in_k0 + 0x1c) = 0;
      iVar2 = FUN_800134dc(iVar3 + -0x6b08);
      *(undefined4 *)(in_k0 + 0x1c) = 1;
      if ((iVar2 != 0) && (iVar3 = FUN_80013484(iVar3 + -0x6b08,iVar2), iVar3 == 0)) {
        FUN_80018560();
        goto LAB_8001c8f4;
      }
    }
    FUN_8001730c(DAT_8002abb4 + -0x6b34);
  }
  else {
LAB_8001c8f4:
    iVar3 = DAT_8002abb4;
    FUN_80013484(DAT_8002abb4 + -0x6b70,0);
    FUN_80013484(DAT_8002abb4 + -0x6b58,0);
    FUN_8001c1f8(DAT_8002abb4 + -0x6b0c,0);
    iVar2 = FUN_800134dc(iVar3 + -0x6b70);
    if ((iVar2 != 0) && (iVar2 = FUN_80022d58(iVar2,0,10), iVar2 != 0)) {
      FUN_80013484(iVar3 + -0x6b70,0);
      FUN_8001f308(0);
      FUN_8001f694(0,0,DAT_8002abb4 + -0x6b64);
      FUN_8001f21c();
      iVar1 = 0;
    }
    FUN_80013484(DAT_8002abb4 + -0x6b58,0);
  }
LAB_8001c9fc:
  if ((iVar1 != 0) && (iVar1 = FUN_80019a7c(iVar1,3), iVar3 = DAT_8002abb4, iVar1 != 0)) {
    FUN_80017250(DAT_8002abb4 + -0x7a50);
    FUN_8001730c(DAT_8002abb4 + -0x6b54);
    FUN_80017250(iVar3 + -0x7a50);
  }
  FUN_8001af5c();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


