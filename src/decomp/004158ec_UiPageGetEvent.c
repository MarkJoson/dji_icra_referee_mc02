/* 004158ec UiPageGetEvent */

bool UiPageGetEvent(int param_1,uint param_2)

{
  return (param_2 & *(uint *)(param_1 + 8)) != 0;
}


