/* 0042cc5c RobotCfgTab_GetHeatLimit */

int RobotCfgTab_GetHeatLimit(uint shooter_idx)

{
  /* wave 2: shooter_idx selects the shooter heat limit entry. */
  return (shooter_idx & 0xff) * 0x13 + 0x1897d7c;
}


