/* 0042d824 GetRobotTypeStr */

undefined1 * GetRobotTypeStr(byte param_1)

{
  if (param_1 == 6) {
    return COMM_ROBOT_TYPE_DARTLAUNCH;
  }
  if (param_1 < 7) {
    if (param_1 == 3) {
      return COMM_ROBOT_TYPE_ENGINEER;
    }
    if (param_1 < 4) {
      if (param_1 == 1) {
        return COMM_ROBOT_TYPE_STANDARD;
      }
      if (param_1 == 2) {
        return COMM_ROBOT_TYPE_HERO;
      }
    }
    else {
      if (param_1 == 4) {
        return COMM_ROBOT_TYPE_SENTRY;
      }
      if (param_1 == 5) {
        return COMM_ROBOT_TYPE_AERIAL;
      }
    }
  }
  else {
    if (param_1 == 0x41) {
      return COMM_ROBOT_TYPE_EQUIPMENT_X;
    }
    if (param_1 < 0x42) {
      if (param_1 == 7) {
        return COMM_ROBOT_TYPE_RADAR;
      }
      if (param_1 == 8) {
        return COMM_ROBOT_TYPE_OUTPOST;
      }
    }
    else {
      if (param_1 == 0x43) {
        return COMM_ROBOT_TYPE_EQUIPMENT_Z;
      }
      if (param_1 < 0x43) {
        return COMM_ROBOT_TYPE_EQUIPMENT_Y;
      }
      if (param_1 == 0x80) {
        return COMM_ROBOT_TYPE_BASE;
      }
    }
  }
  return COMM_ROBOT_INVAILID;
}


