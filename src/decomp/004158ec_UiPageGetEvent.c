/* 004158ec UiPageGetEvent */

bool UiPageGetEvent(int page,uint event_mask) /* page: page object, event_mask: event bits */

{
  return (event_mask & *(uint *)(page + 8)) != 0;
}


