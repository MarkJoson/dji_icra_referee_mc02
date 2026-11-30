/* 004313b0 WIFI_UpdateConnStat */

undefined4 WIFI_UpdateConnStat(void)

{
  int iVar1;
  uint uVar2;
  size_t sVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  unsigned char __pad16[16]; unsigned char __frame[52];
#define local_40 (*( undefined1 (*)[2] )( __frame + 0 ))
#define local_3e (*( undefined2 * )( __frame + 2 ))
#define local_3c (*( char (*)[40] )( __frame + 4 ))

  iVar1 = wifi_get_link_info(local_40,0);
  if (iVar1 != 0) {
    return 0xfffffffe;
  }
  uVar2 = pthread_mutex_trylock((pthread_mutex_t *)&DAT_0048a2a4);
  if ((uVar2 & 0xff) != 0) {
    return 0xffffffff;
  }
  DAT_0048a05c = local_40[0];
  DAT_0048a05d = local_40[1];
  DAT_0048a05e = local_3e;
  sVar3 = strlen(&DAT_0048a280);
  if ((sVar3 & 0xff) != 0) {
    iVar1 = strncmp(&DAT_0048a280,local_3c,0x20);
    uVar6 = 0;
    if (iVar1 == 0) goto LAB_004315d0;
  }
  uVar2 = 0;
  puVar5 = local_40;
  do {
    uVar4 = uVar2 & 0xff;
    if (puVar5[4] == '\n') goto LAB_00431474;
    uVar2 = uVar2 + 1;
    puVar5 = local_40 + uVar2;
  } while (uVar2 != 0x20);
  uVar4 = 0x1f;
LAB_00431474:
  local_3c[uVar4] = '\0';
  strncpy(&DAT_0048a280,local_3c,0x20);
  DAT_0048a29f = 0;
  iVar1 = strcmp(local_3c,"uNkNoWn1297nxiFwp2Lk");
  if (((iVar1 == 0) || (iVar1 = strcmp(local_3c,"unknown"), iVar1 == 0)) || (local_3c[0] == '\0')) {
    DAT_0048a054 = 0;
    DAT_0048a05c = 0;
    DAT_0048a05d = 0;
    DAT_0048a05e = 0;
  }
  else {
    iVar1 = strcmp(local_3c,rm_game_ssid_ext);
    if (iVar1 == 0) {
      iVar1 = RobotState_GetArea();
      uVar6 = 1;
      if (iVar1 != 1) goto LAB_0043150c;
    }
    else {
LAB_0043150c:
      iVar1 = strcmp(local_3c,rm_ready_ssid_ext);
      if ((iVar1 == 0) &&
         ((iVar1 = RobotState_GetArea(), iVar1 == 2 || (iVar1 = RobotState_GetArea(), iVar1 == 3))))
      {
        uVar6 = 2;
      }
      else {
        iVar1 = strcmp(local_3c,rm_game_unofficial_ssid_ext);
        if ((iVar1 == 0) && (iVar1 = RobotState_GetArea(), iVar1 == 4)) {
          uVar6 = 3;
        }
        else {
          iVar1 = strcmp(local_3c,rm_ready_unofficial_ssid_ext);
          uVar6 = 5;
          if (iVar1 == 0) {
            iVar1 = RobotState_GetArea();
            if ((iVar1 == 5) || (iVar1 = RobotState_GetArea(), iVar1 == 6)) {
              uVar6 = 4;
            }
            else {
              uVar6 = 5;
            }
          }
        }
      }
    }
    DAT_0048a054 = uVar6;
  }
  uVar6 = 1;
LAB_004315d0:
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a2a4);
  return uVar6;
}


