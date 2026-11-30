/* 0042d9cc GetRobotNameStrDynamic */

undefined * GetRobotNameStrDynamic(uint robot_id)

{
  char *fmt;
  
  robot_id = robot_id & 0xff;
  if (robot_id < 0x65) {
    fmt = "Red %d";
  }
  else {
    fmt = "Blue %d";
    robot_id = robot_id - 100;
  }
  sprintf(&g_robot_name_buf,fmt,robot_id);
  return &g_robot_name_buf;
}


