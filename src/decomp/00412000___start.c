/* 00412000 __start */

void processEntry __start(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 auStack_20 [16];
  undefined *local_10;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_c (*( undefined4 * )( __frame + 0 ))
  undefined1 *local_8;
  
  local_8 = auStack_20;
  local_10 = p_got_fini;
  local_c = param_1;
  (*(code *)p_got_u_clibc_main)(p_got_main,param_2,&param_3,p_got_init);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


