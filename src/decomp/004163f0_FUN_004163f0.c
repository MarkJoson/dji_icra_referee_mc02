/* 004163f0 imu_calib_ack_handle (was FUN_004163f0) */
void imu_calib_ack_handle(undefined4 ctx,int ack_packet) __asm__("FUN_004163f0");
void imu_calib_ack_handle(undefined4 ctx,int ack_packet) /* ctx: unused, ack_packet: calibration ack message */

{
  imuCalibAck = *(undefined1 *)(ack_packet + 0xf);
  return;
}


