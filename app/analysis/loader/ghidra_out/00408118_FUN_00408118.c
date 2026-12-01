/* 00408118 FUN_00408118 */

void FUN_00408118(undefined1 param_1)

{
  switch(param_1) {
  case 1:
  case 3:
    goto switchD_0040812c_caseD_1;
  case 2:
    *PTR_DAT_00408154 = 0;
switchD_0040812c_caseD_1:
    FUN_004085c0(0);
    return;
  case 4:
    *PTR_DAT_00408154 = *PTR_DAT_00408154 + '\x01';
    return;
  default:
    return;
  }
}


