/* 0041c7f0 ui_lang_init_dynamicy_str */

#define k_param_read_ok 0x94
#define k_dynamic_str_magic -0x78ed45ff
#define k_param_id_dynamic_str 0xb
#define k_dynamic_str_size 0x90
void ui_lang_init_dynamicy_str(void) /* loads the dynamic language string block once */

{
  int read_rc; /* param_read return code */
  unsigned char __pad16[16]; unsigned char __frame[164];
#define magic_word (*( int_u * )( __frame + 0 )) /* dynamic string magic word */
  undefined1 dyn_str_buf [148]; /* dynamic string buffer */
  
  if (dynamic_str_initflag == '\0') {
    read_rc = param_read(0,k_param_id_dynamic_str,0);
    if ((read_rc == k_param_read_ok) && (param_read(0,k_param_id_dynamic_str,&magic_word), magic_word == k_dynamic_str_magic)) {
      memcpy(dynamic_str,dyn_str_buf,k_dynamic_str_size);
    }
    dynamic_str_initflag = '\x01';
  }
  return;
}


