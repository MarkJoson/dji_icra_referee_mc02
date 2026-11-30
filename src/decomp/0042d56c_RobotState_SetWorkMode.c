/* 0042d56c RobotState_SetWorkMode */

void RobotState_SetWorkMode(int param_1)

{
  if ((param_1 == 1) && (DAT_00491e10 == '\x02')) {
    DAT_00491e10 = 3;
    return;
  }
  DAT_00491e10 = (char)param_1;
  return;
}


