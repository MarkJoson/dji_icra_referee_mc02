/* 0041c7f0 ui_lang_init_dynamicy_str */

void ui_lang_init_dynamicy_str(void)

{
  int iVar1;
  unsigned char __pad16[16]; unsigned char __frame[164];
#define local_a0 (*( int_u * )( __frame + 0 ))
  undefined1 auStack_9c [148];
  
  if (dynamic_str_initflag == '\0') {
    iVar1 = param_read(0,0xb,0);
    if ((iVar1 == 0x94) && (param_read(0,0xb,&local_a0), local_a0 == -0x78ed45ff)) {
      memcpy(dynamic_str,auStack_9c,0x90);
    }
    dynamic_str_initflag = '\x01';
  }
  return;
}


