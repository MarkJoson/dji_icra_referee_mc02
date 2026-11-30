/* 0042d824 GetRobotTypeStr */

undefined1 * GetRobotTypeStr(byte robot_type)

{
  if (robot_type == 6) {
    return COMM_ROBOT_TYPE_DARTLAUNCH;
  }
  if (robot_type < 7) {
    if (robot_type == 3) {
      return COMM_ROBOT_TYPE_ENGINEER;
    }
    if (robot_type < 4) {
      if (robot_type == 1) {
        return COMM_ROBOT_TYPE_STANDARD;
      }
      if (robot_type == 2) {
        return COMM_ROBOT_TYPE_HERO;
      }
    }
    else {
      if (robot_type == 4) {
        return COMM_ROBOT_TYPE_SENTRY;
      }
      if (robot_type == 5) {
        return COMM_ROBOT_TYPE_AERIAL;
      }
    }
  }
  else {
    if (robot_type == 0x41) {
      return COMM_ROBOT_TYPE_EQUIPMENT_X;
    }
    if (robot_type < 0x42) {
      if (robot_type == 7) {
        return COMM_ROBOT_TYPE_RADAR;
      }
      if (robot_type == 8) {
        return COMM_ROBOT_TYPE_OUTPOST;
      }
    }
    else {
      if (robot_type == 0x43) {
        return COMM_ROBOT_TYPE_EQUIPMENT_Z;
      }
      if (robot_type < 0x43) {
        return COMM_ROBOT_TYPE_EQUIPMENT_Y;
      }
      if (robot_type == 0x80) {
        return COMM_ROBOT_TYPE_BASE;
      }
    }
  }
  return COMM_ROBOT_INVAILID;
}


