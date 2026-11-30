/* 00412000 __start */

void processEntry __start(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 auStack_20 [16];
  undefined *local_10;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_c (*( undefined4 * )( __frame + 0 ))
  undefined1 *local_8;
  
  local_8 = auStack_20;
  local_10 = PTR__fini_0048a7b0;
  local_c = param_1;
  (*(code *)PTR___uClibc_main_0048a7b4)(PTR_main_0048a7a8,param_2,&param_3,PTR__init_0048a7ac);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


