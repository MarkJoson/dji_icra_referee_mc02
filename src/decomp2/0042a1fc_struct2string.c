/* 0042a1fc struct2string */

void struct2string(void *param_1,void *param_2,size_t param_3)

{
  void *pvVar1;
  
  pvVar1 = memcpy(param_1,param_2,param_3);
  *(undefined1 *)((int)pvVar1 + param_3) = 0;
  return;
}


