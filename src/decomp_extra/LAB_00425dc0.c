/* LAB_00425dc0 */

void module_mon_set_mark_timestamp_cb(undefined4 param_1,int param_2)

{
  sysparam_set_mark_timestamp(param_2 + 0xf);
  sysparam_save();
  return;
}


