/* 0041c4f4 get_key_raw_value */

void get_key_raw_value(int p_key_val0,int p_key_val1,int p_key_val2,int p_key_val3) /* p_key_val0..3: out raw key values (0 = pressed) */

{
  int raw_rc; /* key_read_raw result */
  
  if ((((p_key_val0 != 0) && (p_key_val1 != 0)) && (p_key_val2 != 0)) && (p_key_val3 != 0)) {
    raw_rc = key_read_raw(0x10);
    *(bool *)p_key_val0 = raw_rc == 0;
    raw_rc = key_read_raw(0xe);
    *(bool *)p_key_val1 = raw_rc == 0;
    raw_rc = key_read_raw(0xc);
    *(bool *)p_key_val2 = raw_rc == 0;
    raw_rc = key_read_raw(0xb);
    *(bool *)p_key_val3 = raw_rc == 0;
  }
  return;
}


