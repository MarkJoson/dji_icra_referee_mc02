/* 0042da54 transform_idx_to_module_type */

char transform_idx_to_module_type(byte *param_1)

{
  byte bVar1;
  char cVar2;
  
  bVar1 = *param_1;
  if (bVar1 == 0xe) {
    cVar2 = -1;
    if ((param_1[1] & 0x1f) == 0) {
      return '\x10';
    }
  }
  else if (bVar1 < 0xf) {
    if (bVar1 == 4) {
      cVar2 = -1;
      if ((param_1[1] & 0x1f) == 0) {
        return '\x0e';
      }
    }
    else if (bVar1 < 5) {
      if (bVar1 == 2) {
        cVar2 = -1;
        if ((param_1[1] & 0x1f) < 10) {
          return (param_1[1] & 0x1f) + 1;
        }
      }
      else {
        if (bVar1 != 3) {
          return -1;
        }
        cVar2 = -1;
        if ((param_1[1] & 0x1f) < 3) {
          return (param_1[1] & 0x1f) + 0xb;
        }
      }
    }
    else {
      if (bVar1 == 5) {
        return -((param_1[1] & 0x1f) != 0);
      }
      if (bVar1 != 6) {
        return -1;
      }
      cVar2 = -1;
      if ((param_1[1] & 0x1f) == 0) {
        return '\x0f';
      }
    }
  }
  else if (bVar1 == 0x20) {
    cVar2 = -1;
    if ((param_1[1] & 0x1f) < 7) {
      return (param_1[1] & 0x1f) + 0x13;
    }
  }
  else if (bVar1 < 0x21) {
    if (bVar1 == 0xf) {
      cVar2 = -1;
      if ((param_1[1] & 0x1f) == 0) {
        return '\x11';
      }
    }
    else {
      if (bVar1 != 0x10) {
        return -1;
      }
      cVar2 = -1;
      if ((param_1[1] & 0x1f) == 0) {
        return '\x12';
      }
    }
  }
  else if (bVar1 == 0x22) {
    cVar2 = -1;
    if ((param_1[1] & 0x1f) < 3) {
      cVar2 = (param_1[1] & 0x1f) + 0x1d;
    }
  }
  else if (bVar1 < 0x22) {
    cVar2 = -1;
    if ((param_1[1] & 0x1f) < 3) {
      return (param_1[1] & 0x1f) + 0x1a;
    }
  }
  else {
    if (bVar1 != 0x80) {
      return -1;
    }
    cVar2 = -1;
    if ((param_1[1] & 0x1f) == 0) {
      return ' ';
    }
  }
  return cVar2;
}


