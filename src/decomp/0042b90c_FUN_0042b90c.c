/* 0042b90c ui_port_is_valid (was FUN_0042b90c) */
bool ui_port_is_valid(int port) __asm__("FUN_0042b90c");
bool ui_port_is_valid(int port)

{
  /* wave 2: port is validated against the robot id and returns port_ok. */
  char robot_id;
  bool port_ok;
  
  robot_id = sysparam_get_robotid();
  if (((0x13 < port - 1U) && (5 < port - 0x101U)) || (port_ok = true, 0x13 < (byte)(robot_id - 1U))
     ) {
    if ((port - 0x65U < 0x14) || (port_ok = false, port - 0x165U < 6)) {
      port_ok = (byte)(robot_id + 0x9bU) < 0x14;
    }
  }
  return port_ok;
}


