extern void dbgv(const char*,unsigned);
/* 0043c15c protocol_flush_list */

#define CB_K(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)

undefined4 protocol_flush_list(int_u *param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  bool bVar4;
  int_u *piVar5;
  uint uVar6;
  int iVar7;
  int_u *piVar8;
  int_u *piVar9;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define local_38 (*( undefined1 (*)[20] )( __frame + 0 ))
  if (*(char *)((int)param_1 + 0x17) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 7));
    piVar8 = (int_u *)param_1[3];
    piVar9 = (int_u *)((int_u *)param_1[3])[1];
    while (piVar8 != param_1 + 2) {
      if (*(char *)(piVar8 + 4) == -1) {
        if (CB_K(piVar8[8])) {
          dbgv("flush8",(unsigned)piVar8);
          dbgv("flushcb8",(unsigned)piVar8[8]);
          (*(code *)piVar8[8])(piVar8,1);
        }
        piVar5 = (int_u *)piVar8[1];
        iVar7 = *piVar8;
        *(int_u **)(iVar7 + 4) = piVar5;
        *piVar5 = iVar7;
LAB_0043c270:
        protocol_port_free(piVar8);
        *(char *)((int)param_1 + 0x17) = *(char *)((int)param_1 + 0x17) + -1;
      }
      else {
        iVar7 = protocol_port_get_time();
        if ((uint)*(ushort *)((int)piVar8 + 0x1a) < (uint)(iVar7 - piVar8[7])) {
          if (*(char *)(piVar8 + 4) == '\0') {
            if (CB_K(piVar8[8])) {
          dbgv("flush8",(unsigned)piVar8);
          dbgv("flushcb8",(unsigned)piVar8[8]);
              (*(code *)piVar8[8])(piVar8,0);
            }
            *(int_u *)piVar8[1] = *piVar8;
            *(int_u *)(*piVar8 + 4) = piVar8[1];
            goto LAB_0043c270;
          }
          *(char *)(piVar8 + 4) = *(char *)(piVar8 + 4) + -1;
          *(char *)((int)piVar8 + 0x11) = *(char *)((int)piVar8 + 0x11) + '\x01';
          if (CB_K(piVar8[9])) {
          dbgv("flush9",(unsigned)piVar8);
          dbgv("flushcb9",(unsigned)piVar8[9]);
            (*(code *)piVar8[9])(piVar8);
          }
          protocol_link_test_resend_flush_hook(piVar8);
          iVar7 = piVar8[2];
          uVar3 = *(undefined2 *)(piVar8 + 3);
          uVar2 = *(undefined1 *)((int)piVar8 + 0x12);
          for (uVar6 = 0; uVar6 < 7; uVar6 = uVar6 + 1) {
            local_38[uVar6] = *(undefined1 *)((int)piVar8 + uVar6 + 0x13);
          }
          protocol_port_transmit(param_1 + 4,iVar7,uVar3,uVar2);
          iVar7 = protocol_port_get_time();
          piVar8[7] = iVar7;
        }
      }
      piVar8 = piVar9;
      piVar9 = (int_u *)piVar9[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 7));
  }
  if (*(char *)((int)param_1 + 0x16) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 7));
    piVar8 = (int_u *)param_1[1];
    piVar9 = (int_u *)((int_u *)param_1[1])[1];
    while (piVar8 != param_1) {
      cVar1 = *(char *)(piVar8 + 4);
      if (cVar1 != '\0') {
        *(char *)(piVar8 + 4) = cVar1 + -1;
        if ((cVar1 == '\x01') && (*(short_u *)((int)piVar8 + 0x1a) == 0)) {
          if (CB_K(piVar8[8])) {
          dbgv("flush8",(unsigned)piVar8);
          dbgv("flushcb8",(unsigned)piVar8[8]);
            (*(code *)piVar8[8])(piVar8,1);
          }
          bVar4 = true;
          *(int_u *)piVar8[1] = *piVar8;
          *(int_u *)(*piVar8 + 4) = piVar8[1];
        }
        else {
          bVar4 = false;
          *(int_u *)piVar8[1] = *piVar8;
          *(int_u *)(*piVar8 + 4) = piVar8[1];
          iVar7 = param_1[2];
          *(int_u **)(iVar7 + 4) = piVar8;
          *piVar8 = iVar7;
          piVar8[1] = (int)(param_1 + 2);
          param_1[2] = (int)piVar8;
          *(char *)((int)param_1 + 0x17) = *(char *)((int)param_1 + 0x17) + '\x01';
          iVar7 = protocol_port_get_time();
          piVar8[7] = iVar7;
        }
        if (CB_K(piVar8[9])) {
          dbgv("flush9",(unsigned)piVar8);
          dbgv("flushcb9",(unsigned)piVar8[9]);
          (*(code *)piVar8[9])(piVar8);
        }
        *(char *)((int)param_1 + 0x16) = *(char *)((int)param_1 + 0x16) + -1;
        iVar7 = piVar8[2];
        uVar3 = *(undefined2 *)(piVar8 + 3);
        uVar2 = *(undefined1 *)((int)piVar8 + 0x12);
        for (uVar6 = 0; uVar6 < 7; uVar6 = uVar6 + 1) {
          local_38[uVar6] = *(undefined1 *)((int)piVar8 + uVar6 + 0x13);
        }
        protocol_port_transmit(param_1 + 4,iVar7,uVar3,uVar2);
        if (bVar4) {
          protocol_port_free(piVar8);
        }
      }
      piVar8 = piVar9;
      piVar9 = (int_u *)piVar9[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 7));
  }
  return 0;
}


