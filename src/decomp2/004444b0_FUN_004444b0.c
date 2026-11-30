/* 004444b0 FUN_004444b0 */

undefined4 FUN_004444b0(undefined1 *param_1,undefined1 *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((param_1 == (undefined1 *)0x0) || (param_2 == (undefined1 *)0x0)) {
switchD_004444e0_default:
    uVar1 = 0;
  }
  else {
    switch(param_3) {
    case 0:
    case 4:
      *param_1 = *param_2;
      uVar1 = 1;
      break;
    case 1:
    case 5:
      *param_1 = *param_2;
      param_1[1] = param_2[1];
      uVar1 = 2;
      break;
    case 2:
    case 6:
    case 8:
      memcpy(param_1,param_2,4);
      uVar1 = 4;
      break;
    case 3:
    case 7:
    case 9:
      memcpy(param_1,param_2,8);
      uVar1 = 8;
      break;
    default:
      goto switchD_004444e0_default;
    }
  }
  return uVar1;
}


