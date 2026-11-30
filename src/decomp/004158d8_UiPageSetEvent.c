/* 004158d8 UiPageSetEvent */

void UiPageSetEvent(int page,uint event_mask) /* page: page object, event_mask: event bits */

{
  *(uint *)(page + 8) = *(uint *)(page + 8) | event_mask;
  return;
}


