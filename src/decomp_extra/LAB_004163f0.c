/* LAB_004163f0 */

void imu_calib_ack_handle(undefined4 param_1,int param_2)

{
  imuCalibAck = *(undefined1 *)(param_2 + 0xf);
  return;
}


