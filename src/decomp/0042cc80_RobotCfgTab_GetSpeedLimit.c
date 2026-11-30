/* 0042cc80 RobotCfgTab_GetSpeedLimit */

int RobotCfgTab_GetSpeedLimit(uint shooter_idx)

{
  /* wave 2: shooter_idx selects the shooter speed limit entry. */
  return (shooter_idx & 0xff) * 0x12 + 0x1897d46;
}


