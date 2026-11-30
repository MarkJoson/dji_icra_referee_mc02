/* 0042a1fc struct2string */

void struct2string(void *dst,void *src,size_t len)

{
  void *copy_ptr;
  
  copy_ptr = memcpy(dst,src,len);
  *(undefined1 *)((int)copy_ptr + len) = 0;
  return;
}


