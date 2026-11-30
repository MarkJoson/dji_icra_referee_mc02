/* 00421c14 ui_lang_set_dynamicy_str */

/* file-local dynamic-language constants */
#define k_ui_lang_dynamic_size 0x90 /* bytes of the dynamic string table */
#define k_ui_lang_param_magic 0x8712ba01 /* first word of the persisted language block */
#define k_ui_lang_param_block_size 0x94 /* magic word + string table */

void ui_lang_set_dynamicy_str(void *lang_blob_src,char persist)

{
  unsigned char __pad16[16]; unsigned char __frame[164];
#define param_block_magic (*( undefined4 * )( __frame + 0 ))
  undefined1 dyn_str_copy [152]; /* string table copied next to the magic */
  
  memcpy(dynamic_str,lang_blob_src,k_ui_lang_dynamic_size);
  if (persist != '\0') {
    if (dynamic_str_initflag == '\0') {
      ui_lang_init_dynamicy_str();
    }
    memcpy(dynamic_str,lang_blob_src,k_ui_lang_dynamic_size);
    memcpy(dyn_str_copy,dynamic_str,k_ui_lang_dynamic_size);
    param_block_magic = k_ui_lang_param_magic;
    param_write(0,0xb,&param_block_magic,k_ui_lang_param_block_size);
  }
  dynamic_str_initflag = 1;
  return;
}


