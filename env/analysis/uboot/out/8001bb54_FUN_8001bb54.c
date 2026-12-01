/* 8001bb54 FUN_8001bb54 */

void FUN_8001bb54(int param_1,code *param_2)

{
  int iVar1;
  
  iVar1 = DAT_8002abb4;
  if (param_1 == 0) {
    do {
      iVar1 = (*param_2)();
    } while (-1 < iVar1);
    FUN_8001e5dc(250000);
    return;
  }
  if (*(int *)(DAT_8002abb4 + -0x43ec) - 1U < 2) {
    FUN_80017204(0x18);
    FUN_80017204(0x18);
    FUN_80017204(0x18);
    FUN_80017204(0x18);
    FUN_80017204(8);
    FUN_80017204(8);
    FUN_80017204(8);
    FUN_80017204(8);
    FUN_8001b128();
    *(undefined4 *)(iVar1 + -0x43d4) = 1;
  }
  return;
}


