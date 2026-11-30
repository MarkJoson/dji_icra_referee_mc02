/* 004396b0 wifi_event_catch_deamon */

/* WARNING: Removing unreachable block (ram,0x00439790) */

void wifi_event_catch_deamon(void)

{
  longlong lVar1;
  int iVar2;
  FILE *__stream;
  char *pcVar3;
  size_t sVar4;
  undefined **ppuVar5;
  char *__needle;
  char acStack_238 [512];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define local_38 (*( timeval * )( __frame + 0 ))
#define local_30 (*( int (*)[2] )( __frame + 8 ))

  __stream = popen("iw event","r");
  lVar1 = CONCAT44(DAT_00492e88,DAT_00492e8c);
  iVar2 = DAT_0048a310;
LAB_00439714:
  do {
    do {
      DAT_0048a310 = iVar2;
      DAT_00492e88 = (undefined4)((ulonglong)lVar1 >> 0x20);
      DAT_00492e8c = (undefined4)lVar1;
      pcVar3 = fgets(acStack_238,0x200,__stream);
      lVar1 = CONCAT44(DAT_00492e88,DAT_00492e8c);
      iVar2 = DAT_0048a310;
    } while (pcVar3 == (char *)0x0);
    local_30[0] = 0;
    ppuVar5 = &PTR_s_reason_00473d90;
    do {
      lVar1 = CONCAT44(DAT_00492e88,DAT_00492e8c);
      iVar2 = DAT_0048a310;
      if (ppuVar5 == (undefined **)&DAT_00473da4) goto LAB_00439714;
      __needle = *ppuVar5;
      pcVar3 = strstr(acStack_238,__needle);
      ppuVar5 = ppuVar5 + 1;
    } while (pcVar3 == (char *)0x0);
    sVar4 = strlen(__needle);
    sscanf(pcVar3 + sVar4,"%d",local_30);
    lVar1 = CONCAT44(DAT_00492e88,DAT_00492e8c);
    iVar2 = local_30[0];
    if (local_30[0] == 0) {
      gettimeofday(&local_38,(__timezone_ptr_t)0x0);
      lVar1 = (longlong)local_38.tv_sec * 1000 + (longlong)(local_38.tv_usec / 1000);
      iVar2 = local_30[0];
    }
  } while( true );
}


