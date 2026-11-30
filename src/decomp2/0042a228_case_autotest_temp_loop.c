/* 0042a228 case_autotest_temp_loop */

void case_autotest_temp_loop(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar1 = __addsf3(chassis_power,DAT_00446434);
  chassis_power = uVar1;
  uVar2 = __addsf3(gimbal_power,DAT_00446434);
  gimbal_power = uVar2;
  uVar3 = __addsf3(shooter_power,DAT_00446434);
  shooter_power = uVar3;
  obse_str = uVar1;
  DAT_01897ca0 = __addsf3(uVar2,DAT_004472c8);
  DAT_01897ca4 = __addsf3(uVar3,DAT_00449d98);
  return;
}


