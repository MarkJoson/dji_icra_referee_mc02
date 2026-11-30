/* 00412718 sysparam_set_robotid */

/* file-local robot-id scheme constants */
#define k_robot_id_scheme2_max 0xc9 /* ids below this belong to the 101..200 second scheme */
#define k_robot_id_scheme2_offset 0x9c /* subtract 100 modulo 256 to normalize scheme 2 ids */

void sysparam_set_robotid(byte robot_id)

{
  byte lookup_id;
  uint robot_type;
  
  if (robot_id < k_robot_id_scheme2_max) {
    lookup_id = robot_id;
    if (100 < robot_id) {
      lookup_id = robot_id + k_robot_id_scheme2_offset;
    }
    switch(lookup_id) {
    case 1:
      robot_type = 2;
      break;
    case 2:
      robot_type = 3;
      break;
    case 3:
    case 4:
    case 5:
      robot_type = 1;
      break;
    case 6:
      robot_type = 5;
      break;
    case 7:
      robot_type = 4;
      break;
    case 8:
      robot_type = 6;
      break;
    case 9:
      robot_type = 7;
      break;
    case 10:
      robot_type = 0x80;
      break;
    case 0xb:
      robot_type = 8;
      break;
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
      goto switchD_00412788_caseD_c;
    default:
      robot_type = 0;
    }
  }
  else {
switchD_00412788_caseD_c:
    robot_type = (uint)g_sysparam_robot_type;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  if (2 < robot_type - 1) {
    g_sysparam_fun_mask = g_sysparam_fun_mask & 0xfffffff7;
  }
  g_sysparam_robot_color = '\x01';
  if (100 < robot_id) {
    g_sysparam_robot_color = (robot_id < k_robot_id_scheme2_max) << 1;
  }
  g_sysparam_robot_type = (byte)robot_type;
  g_sysparam_dirty = 1;
  g_sysparam_robot_id = robot_id;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}


