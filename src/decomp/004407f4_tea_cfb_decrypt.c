/* 004407f4 tea_cfb_decrypt */

void tea_cfb_decrypt(int param_1,undefined1 *param_2,undefined1 *param_3,uint param_4)

{
  undefined1 *__dest;
  undefined1 *puVar1;
  uint __n;
  uint uVar2;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_40 (*( undefined4 * )( __frame + 0 ))
#define local_3c (*( undefined4 * )( __frame + 4 ))
#define local_38 (*( undefined4 * )( __frame + 8 ))
#define local_34 (*( undefined4 * )( __frame + 12 ))
#define local_30 (*( undefined4 * )( __frame + 16 ))
#define local_2c (*( undefined4 * )( __frame + 20 ))

  local_30 = 0;
  local_2c = 0;
  local_38 = 0;
  local_34 = 0;
  local_40 = 0;
  local_3c = 0;
  if (param_4 != 0) {
    __n = param_4 & 7;
    memcpy(&local_38,(void *)(param_1 + 0x10),8);
    __dest = param_2;
    puVar1 = param_3;
    for (uVar2 = 0; uVar2 != param_4 >> 3; uVar2 = uVar2 + 1) {
      FUN_00440480(&local_38,param_1);
      local_40 = CONCAT31(CONCAT21(CONCAT11(puVar1[3],puVar1[2]),puVar1[1]),*puVar1);
      local_3c = CONCAT31(CONCAT21(CONCAT11(puVar1[7],puVar1[6]),puVar1[5]),puVar1[4]);
      FUN_00440500(__dest,puVar1,&local_38);
      local_38 = local_40;
      local_34 = local_3c;
      local_40 = CONCAT31(CONCAT21(CONCAT11(__dest[3],__dest[2]),__dest[1]),*__dest);
      local_3c = CONCAT31(CONCAT21(CONCAT11(__dest[7],__dest[6]),__dest[5]),__dest[4]);
      memcpy(__dest,&local_40,8);
      __dest = __dest + 8;
      puVar1 = puVar1 + 8;
    }
    if (__n != 0) {
      memcpy(&local_30,param_3 + uVar2 * 8,__n);
      memset((void *)((int)&local_30 + __n),0,8 - __n);
      FUN_00440480(&local_38,param_1);
      FUN_00440500(&local_30,param_3 + uVar2 * 8,&local_38);
      local_40 = CONCAT31(CONCAT21(CONCAT11((char)local_30,local_30._2_1_),local_30._1_1_),
                          local_30._0_1_);
      local_3c = CONCAT31(CONCAT21(CONCAT11((char)local_2c,local_2c._2_1_),local_2c._1_1_),
                          local_2c._0_1_);
      memcpy(param_2 + uVar2 * 8,&local_40,__n);
    }
  }
  return;
}


