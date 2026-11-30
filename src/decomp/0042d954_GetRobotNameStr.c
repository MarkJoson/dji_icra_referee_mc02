/* 0042d954 GetRobotNameStr */

undefined * GetRobotNameStr(uint robot_id)

{
  undefined **p_name_table;
  
  robot_id = robot_id & 0xff;
  if (robot_id < 0xc9) {
    if (100 < robot_id) {
      robot_id = robot_id - 0x53 & 0xff;
    }
    if (0x22 < robot_id) {
      return COMM_ROBOT_INVAILID;
    }
    p_name_table = &p_comm_robot_id_red_name_table;
  }
  else {
    robot_id = robot_id + 0x38 & 0xff;
    if (10 < robot_id) {
      return COMM_ROBOT_INVAILID;
    }
    p_name_table = &p_comm_robot_id_neutral_name_table;
  }
  return p_name_table[robot_id - 1];
}


