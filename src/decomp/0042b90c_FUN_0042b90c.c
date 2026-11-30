/* 0042b90c FUN_0042b90c */

bool FUN_0042b90c(int param_1)

{
  char cVar1;
  bool bVar2;
  
  cVar1 = sysparam_get_robotid();
  if (((0x13 < param_1 - 1U) && (5 < param_1 - 0x101U)) || (bVar2 = true, 0x13 < (byte)(cVar1 - 1U))
     ) {
    if ((param_1 - 0x65U < 0x14) || (bVar2 = false, param_1 - 0x165U < 6)) {
      bVar2 = (byte)(cVar1 + 0x9bU) < 0x14;
    }
  }
  return bVar2;
}


