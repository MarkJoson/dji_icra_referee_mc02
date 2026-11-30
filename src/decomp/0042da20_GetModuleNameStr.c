/* 0042da20 GetModuleNameStr */

undefined * GetModuleNameStr(uint module_type)

{
  if ((module_type & 0xff) < 0x21) {
    return (&p_comm_module_name_table)[module_type & 0xff];
  }
  return COMM_ROBOT_INVAILID;
}


