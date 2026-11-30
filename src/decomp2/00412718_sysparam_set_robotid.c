/* 00412718 sysparam_set_robotid */

void sysparam_set_robotid(byte param_1)

{
  byte bVar1;
  uint uVar2;
  
  if (param_1 < 0xc9) {
    bVar1 = param_1;
    if (100 < param_1) {
      bVar1 = param_1 + 0x9c;
    }
    switch(bVar1) {
    case 1:
      uVar2 = 2;
      break;
    case 2:
      uVar2 = 3;
      break;
    case 3:
    case 4:
    case 5:
      uVar2 = 1;
      break;
    case 6:
      uVar2 = 5;
      break;
    case 7:
      uVar2 = 4;
      break;
    case 8:
      uVar2 = 6;
      break;
    case 9:
      uVar2 = 7;
      break;
    case 10:
      uVar2 = 0x80;
      break;
    case 0xb:
      uVar2 = 8;
      break;
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
      goto switchD_00412788_caseD_c;
    default:
      uVar2 = 0;
    }
  }
  else {
switchD_00412788_caseD_c:
    uVar2 = (uint)DAT_0048a85c;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  if (2 < uVar2 - 1) {
    DAT_0048a87c = DAT_0048a87c & 0xfffffff7;
  }
  DAT_0048a880 = '\x01';
  if (100 < param_1) {
    DAT_0048a880 = (param_1 < 0xc9) << 1;
  }
  DAT_0048a85c = (byte)uVar2;
  DAT_0048a848 = 1;
  DAT_0048a85d = param_1;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  return;
}


