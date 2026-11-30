/* 004444b0 autotest_value_copy (was FUN_004444b0) */
undefined4 autotest_value_copy(undefined1 *dst,undefined1 *src,undefined4 type_id) __asm__("FUN_004444b0");
undefined4 autotest_value_copy(undefined1 *dst,undefined1 *src,undefined4 type_id)

{
  undefined4 copied_len;
  
  /* Copy an observable value whose width depends on the type id; return the width. */
  if ((dst == (undefined1 *)0x0) || (src == (undefined1 *)0x0)) {
switchD_004444e0_default:
    copied_len = 0;
  }
  else {
    switch(type_id) {
    case 0:
    case 4:
      *dst = *src;
      copied_len = 1;
      break;
    case 1:
    case 5:
      *dst = *src;
      dst[1] = src[1];
      copied_len = 2;
      break;
    case 2:
    case 6:
    case 8:
      memcpy(dst,src,4);
      copied_len = 4;
      break;
    case 3:
    case 7:
    case 9:
      memcpy(dst,src,8);
      copied_len = 8;
      break;
    default:
      goto switchD_004444e0_default;
    }
  }
  return copied_len;
}


