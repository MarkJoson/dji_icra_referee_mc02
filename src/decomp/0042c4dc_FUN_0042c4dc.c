/* 0042c4dc FUN_0042c4dc */

void FUN_0042c4dc(void)

{
  DAT_00491d34 = -(uint)((workCfgTab[5] & 3) != 0) & 0x7fe;
  if ((workCfgTab[5] & 0x10) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x2800;
  }
  if ((workCfgTab[5] & 0x20) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x1000;
  }
  if ((workCfgTab[5] & 0x80) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x4000;
  }
  if ((workCfgTab[5] & 0x40) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x8000;
  }
  if ((workCfgTab[5] & 8) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x20000;
  }
  if ((workCfgTab[5] & 4) != 0) {
    DAT_00491d34 = DAT_00491d34 | 1;
  }
  if ((workCfgTab[6] & 1) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x10000;
  }
  if ((workCfgTab[6] & 4) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x40000;
  }
  if ((workCfgTab[6] & 0x40) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x3f80000;
  }
  if ((workCfgTab[7] & 4) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0x1c000000;
  }
  if ((workCfgTab[7] & 0x20) != 0) {
    DAT_00491d34 = DAT_00491d34 | 0xe0000000;
  }
  DAT_00491d30 = 0;
  return;
}


