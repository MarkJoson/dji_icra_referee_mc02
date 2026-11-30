/* 0041c4f4 get_key_raw_value */

void get_key_raw_value(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if ((((param_1 != 0) && (param_2 != 0)) && (param_3 != 0)) && (param_4 != 0)) {
    iVar1 = key_read_raw(0x10);
    *(bool *)param_1 = iVar1 == 0;
    iVar1 = key_read_raw(0xe);
    *(bool *)param_2 = iVar1 == 0;
    iVar1 = key_read_raw(0xc);
    *(bool *)param_3 = iVar1 == 0;
    iVar1 = key_read_raw(0xb);
    *(bool *)param_4 = iVar1 == 0;
  }
  return;
}


