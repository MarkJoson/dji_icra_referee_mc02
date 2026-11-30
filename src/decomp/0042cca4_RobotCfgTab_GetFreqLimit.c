/* 0042cca4 RobotCfgTab_GetFreqLimit */

int RobotCfgTab_GetFreqLimit(uint shooter_idx)

{
  /* wave 2: shooter_idx selects the shooter frequency limit entry. */
  return (shooter_idx & 0xff) * 0x12 + 0x1897db5;
}


