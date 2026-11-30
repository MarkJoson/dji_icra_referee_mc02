/* 00421c14 ui_lang_set_dynamicy_str */

void ui_lang_set_dynamicy_str(void *param_1,char param_2)

{
  unsigned char __pad16[16]; unsigned char __frame[164];
#define local_b0 (*( undefined4 * )( __frame + 0 ))
  undefined1 auStack_ac [152];
  
  memcpy(dynamic_str,param_1,0x90);
  if (param_2 != '\0') {
    if (dynamic_str_initflag == '\0') {
      ui_lang_init_dynamicy_str();
    }
    memcpy(dynamic_str,param_1,0x90);
    memcpy(auStack_ac,dynamic_str,0x90);
    local_b0 = 0x8712ba01;
    param_write(0,0xb,&local_b0,0x94);
  }
  dynamic_str_initflag = 1;
  return;
}


