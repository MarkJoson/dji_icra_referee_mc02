/* 00437770 atcah_include_data */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcah_include_data(int_u *include_params)

{
  int pos;
  undefined1 *data_ptr;
  void *dest_ptr;
  
  dest_ptr = (void *)*include_params;
  if ((*(byte *)(include_params + 3) & 0x10) == 0) {
    if ((*(byte *)(include_params + 3) & 0x20) == 0) {
      memset(dest_ptr,0,8);
    }
    else {
      memcpy(dest_ptr,(void *)include_params[1],8);
    }
    pos = *include_params;
    *include_params = pos + 8;
    *(undefined1 *)(pos + 8) = 0;
    *(undefined1 *)(pos + 9) = 0;
    *(undefined1 *)(pos + 10) = 0;
    pos = *include_params + 3;
  }
  else {
    memcpy(dest_ptr,(void *)include_params[1],0xb);
    pos = *include_params + 0xb;
  }
  *include_params = pos;
  data_ptr = (undefined1 *)*include_params;
  *include_params = (int)(data_ptr + 1);
  *data_ptr = *(undefined1 *)(include_params[2] + 8);
  data_ptr = (undefined1 *)*include_params;
  if ((*(byte *)(include_params + 3) & 0x40) == 0) {
    *data_ptr = 0;
    data_ptr[1] = 0;
    data_ptr[2] = 0;
    data_ptr[3] = 0;
  }
  else {
    memcpy(data_ptr,(void *)(include_params[2] + 4),4);
  }
  pos = *include_params;
  *include_params = pos + 5;
  *(undefined1 *)(pos + 4) = *(undefined1 *)include_params[2];
  data_ptr = (undefined1 *)*include_params;
  *include_params = (int)(data_ptr + 1);
  *data_ptr = *(undefined1 *)(include_params[2] + 1);
  data_ptr = (undefined1 *)*include_params;
  if ((*(byte *)(include_params + 3) & 0x40) == 0) {
    *data_ptr = 0;
    data_ptr[1] = 0;
  }
  else {
    pos = include_params[2];
    *data_ptr = *(undefined1 *)(pos + 2);
    data_ptr[1] = *(undefined1 *)(pos + 3);
  }
  *include_params = *include_params + 2;
  return;
}


