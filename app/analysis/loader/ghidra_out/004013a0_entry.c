/* 004013a0 entry */

void processEntry entry(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 auStack_20 [16];
  undefined *local_10;
  undefined4 local_c;
  undefined1 *local_8;
  
  local_8 = auStack_20;
  local_10 = PTR__fini_0041a200;
  local_c = param_1;
  (*(code *)PTR___uClibc_main_0041a204)(PTR_main_1_0041a1f8,param_2,&param_3,PTR__init_0041a1fc);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


