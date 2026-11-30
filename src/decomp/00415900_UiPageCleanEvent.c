/* 00415900 UiPageCleanEvent */

void UiPageCleanEvent(int param_1,uint param_2)

{
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & ~param_2;
  return;
}


