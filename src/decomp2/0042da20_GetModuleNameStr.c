/* 0042da20 GetModuleNameStr */

undefined * GetModuleNameStr(uint param_1)

{
  if ((param_1 & 0xff) < 0x21) {
    return (&PTR_COMM_MODULE_LIGHTIND_0044aba4)[param_1 & 0xff];
  }
  return COMM_ROBOT_INVAILID;
}


