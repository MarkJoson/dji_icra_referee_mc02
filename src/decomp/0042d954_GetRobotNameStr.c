/* 0042d954 GetRobotNameStr */

undefined * GetRobotNameStr(uint param_1)

{
  undefined **ppuVar1;
  
  param_1 = param_1 & 0xff;
  if (param_1 < 0xc9) {
    if (100 < param_1) {
      param_1 = param_1 - 0x53 & 0xff;
    }
    if (0x22 < param_1) {
      return COMM_ROBOT_INVAILID;
    }
    ppuVar1 = &PTR_COMM_ROBOT_ID_RED1_0044ac50;
  }
  else {
    param_1 = param_1 + 0x38 & 0xff;
    if (10 < param_1) {
      return COMM_ROBOT_INVAILID;
    }
    ppuVar1 = &PTR_COMM_ROBOT_ID_NEUTRAL1_0044ac28;
  }
  return ppuVar1[param_1 - 1];
}


