/* 004431ec param_delete */

void param_delete(undefined4 param_handle,undefined4 param_id)

{
  /* Delete a param by writing a zero-length record. */
  param_write(param_handle,param_id,0,0);
  return;
}


