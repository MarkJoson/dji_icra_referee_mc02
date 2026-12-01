/* 80022208 FUN_80022208 */

void FUN_80022208(int param_1,int param_2)

{
  do {
    cacheOp(0x15,param_1);
    param_1 = param_1 + 0x20;
  } while (param_1 != param_2);
  return;
}


