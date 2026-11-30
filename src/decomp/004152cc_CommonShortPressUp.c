/* 004152cc CommonShortPressUp */

void CommonShortPressUp(int page) /* page object; wraps selection up */

{
  char new_index; /* new_index: selection index after moving up */
  
  new_index = *(byte *)(page + 4) - 1;
  if (*(byte *)(page + 4) < 2) {
    new_index = *(char *)(page + 5);
  }
  *(char *)(page + 4) = new_index;
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}


