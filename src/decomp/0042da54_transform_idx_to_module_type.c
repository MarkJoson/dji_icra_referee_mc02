/* 0042da54 transform_idx_to_module_type */

char transform_idx_to_module_type(byte *module_info)

{
  byte module_type;
  char result;
  
  module_type = *module_info;
  if (module_type == 0xe) {
    result = -1;
    if ((module_info[1] & 0x1f) == 0) {
      return '\x10';
    }
  }
  else if (module_type < 0xf) {
    if (module_type == 4) {
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x0e';
      }
    }
    else if (module_type < 5) {
      if (module_type == 2) {
        result = -1;
        if ((module_info[1] & 0x1f) < 10) {
          return (module_info[1] & 0x1f) + 1;
        }
      }
      else {
        if (module_type != 3) {
          return -1;
        }
        result = -1;
        if ((module_info[1] & 0x1f) < 3) {
          return (module_info[1] & 0x1f) + 0xb;
        }
      }
    }
    else {
      if (module_type == 5) {
        return -((module_info[1] & 0x1f) != 0);
      }
      if (module_type != 6) {
        return -1;
      }
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x0f';
      }
    }
  }
  else if (module_type == 0x20) {
    result = -1;
    if ((module_info[1] & 0x1f) < 7) {
      return (module_info[1] & 0x1f) + 0x13;
    }
  }
  else if (module_type < 0x21) {
    if (module_type == 0xf) {
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x11';
      }
    }
    else {
      if (module_type != 0x10) {
        return -1;
      }
      result = -1;
      if ((module_info[1] & 0x1f) == 0) {
        return '\x12';
      }
    }
  }
  else if (module_type == 0x22) {
    result = -1;
    if ((module_info[1] & 0x1f) < 3) {
      result = (module_info[1] & 0x1f) + 0x1d;
    }
  }
  else if (module_type < 0x22) {
    result = -1;
    if ((module_info[1] & 0x1f) < 3) {
      return (module_info[1] & 0x1f) + 0x1a;
    }
  }
  else {
    if (module_type != 0x80) {
      return -1;
    }
    result = -1;
    if ((module_info[1] & 0x1f) == 0) {
      return ' ';
    }
  }
  return result;
}


