/* 00440634 tea_cfb_encrypt */

void tea_cfb_encrypt(int param_1,undefined1 *param_2,int param_3,uint param_4)

{
  undefined1 *puVar1;
  uint __n;
  uint uVar2;
  void *__src;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_38 (*( undefined1 * )( __frame + 0 ))
#define local_37 (*( undefined1 * )( __frame + 1 ))
#define local_36 (*( undefined1 * )( __frame + 2 ))
#define local_35 (*( undefined1 * )( __frame + 3 ))
#define local_34 (*( undefined1 * )( __frame + 4 ))
#define local_33 (*( undefined1 * )( __frame + 5 ))
#define local_32 (*( undefined1 * )( __frame + 6 ))
#define local_31 (*( undefined1 * )( __frame + 7 ))
#define local_30 (*( undefined4 * )( __frame + 8 ))
#define local_2c (*( undefined4 * )( __frame + 12 ))
#define local_28 (*( undefined4 * )( __frame + 16 ))
#define local_24 (*( undefined4 * )( __frame + 20 ))

  local_28 = 0;
  local_24 = 0;
  local_30 = 0;
  local_2c = 0;
  if (param_4 != 0) {
    __n = param_4 & 7;
    memcpy(&local_30,(void *)(param_1 + 0x10),8);
    puVar1 = param_2;
    for (uVar2 = 0; uVar2 != param_4 >> 3; uVar2 = uVar2 + 1) {
      FUN_00440480(&local_30,param_1);
      FUN_00440500(&local_30,param_3 + uVar2 * 8,&local_30);
      *puVar1 = (undefined1)local_30;
      puVar1[1] = local_30._2_1_;
      puVar1[2] = local_30._1_1_;
      puVar1[3] = local_30._0_1_;
      puVar1[4] = (undefined1)local_2c;
      puVar1[5] = local_2c._2_1_;
      puVar1[6] = local_2c._1_1_;
      puVar1[7] = local_2c._0_1_;
      puVar1 = puVar1 + 8;
    }
    if (__n != 0) {
      __src = (void *)(param_3 + uVar2 * 8);
      memcpy(&local_28,__src,__n);
      memset((void *)((int)&local_28 + __n),0,8 - __n);
      FUN_00440480(&local_30,param_1);
      FUN_00440500(&local_28,__src,&local_30);
      local_38 = (undefined1)local_28;
      local_37 = local_28._2_1_;
      local_36 = local_28._1_1_;
      local_35 = local_28._0_1_;
      local_34 = (undefined1)local_24;
      local_33 = local_24._2_1_;
      local_32 = local_24._1_1_;
      local_31 = local_24._0_1_;
      memcpy(param_2 + uVar2 * 8,&local_38,__n);
    }
  }
  return;
}


