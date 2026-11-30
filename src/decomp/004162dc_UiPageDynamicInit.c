/* 004162dc UiPageDynamicInit */

#define k_ui_page_struct_size 0x1b8
#define k_ui_page_item_stride 0x16
void UiPageDynamicInit(undefined4 *out_page,uint item_count,undefined4 page_arg) /* out_page: allocated page, item_count: item count, page_arg: page argument */

{
  void *__s;
  int item_data; /* item record block */
  int item_idx; /* item index */
  
  *out_page = 0;
  __s = (void *)heap_malloc(k_ui_page_struct_size);
  if (__s != (void *)0x0) {
    item_data = heap_malloc((item_count & 0xff) * k_ui_page_item_stride);
    if (item_data == 0) {
      heap_free();
      return;
    }
    memset(__s,0,k_ui_page_struct_size);
    UiPageDeInit(__s);
    *(code **)((int)__s + 0x1a4) = CommonDynamicShortPressEsc;
    *(code **)((int)__s + 0x1a0) = CommonDynamicLongPressEsc;
    for (item_idx = 0; item_idx < (int)(item_count & 0xff); item_idx = item_idx + 1) {
      *(int_u *)((int)__s + item_idx * 4 + 0x14) = item_data;
      item_data = item_data + k_ui_page_item_stride;
    }
    *(undefined4 *)((int)__s + 0x10) = page_arg;
    *(void **)((int)__s + 0xc) = p_ui_page_current;
    p_ui_page_current = __s;
    *(uint *)((int)__s + 8) = *(uint *)((int)__s + 8) | 0x11;
    *out_page = __s;
  }
  return;
}


