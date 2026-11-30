/* 0043c15c protocol_flush_list */

undefined4 protocol_flush_list(int *param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  bool bVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  int *piVar8;
  int *piVar9;
  undefined1 local_38 [20];
  
  if (*(char *)((int)param_1 + 0x17) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 7));
    piVar8 = (int *)param_1[3];
    piVar9 = (int *)((int *)param_1[3])[1];
    while (piVar8 != param_1 + 2) {
      if (*(char *)(piVar8 + 4) == -1) {
        if ((code *)piVar8[8] != (code *)0x0) {
          (*(code *)piVar8[8])(piVar8,1);
        }
        piVar5 = (int *)piVar8[1];
        iVar7 = *piVar8;
        *(int **)(iVar7 + 4) = piVar5;
        *piVar5 = iVar7;
LAB_0043c270:
        protocol_port_free(piVar8);
        *(char *)((int)param_1 + 0x17) = *(char *)((int)param_1 + 0x17) + -1;
      }
      else {
        iVar7 = protocol_port_get_time();
        if ((uint)*(ushort *)((int)piVar8 + 0x1a) < (uint)(iVar7 - piVar8[7])) {
          if (*(char *)(piVar8 + 4) == '\0') {
            if ((code *)piVar8[8] != (code *)0x0) {
              (*(code *)piVar8[8])(piVar8,0);
            }
            *(int *)piVar8[1] = *piVar8;
            *(int *)(*piVar8 + 4) = piVar8[1];
            goto LAB_0043c270;
          }
          *(char *)(piVar8 + 4) = *(char *)(piVar8 + 4) + -1;
          *(char *)((int)piVar8 + 0x11) = *(char *)((int)piVar8 + 0x11) + '\x01';
          if ((code *)piVar8[9] != (code *)0x0) {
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
      piVar9 = (int *)piVar9[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 7));
  }
  if (*(char *)((int)param_1 + 0x16) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 7));
    piVar8 = (int *)param_1[1];
    piVar9 = (int *)((int *)param_1[1])[1];
    while (piVar8 != param_1) {
      cVar1 = *(char *)(piVar8 + 4);
      if (cVar1 != '\0') {
        *(char *)(piVar8 + 4) = cVar1 + -1;
        if ((cVar1 == '\x01') && (*(short *)((int)piVar8 + 0x1a) == 0)) {
          if ((code *)piVar8[8] != (code *)0x0) {
            (*(code *)piVar8[8])(piVar8,1);
          }
          bVar4 = true;
          *(int *)piVar8[1] = *piVar8;
          *(int *)(*piVar8 + 4) = piVar8[1];
        }
        else {
          bVar4 = false;
          *(int *)piVar8[1] = *piVar8;
          *(int *)(*piVar8 + 4) = piVar8[1];
          iVar7 = param_1[2];
          *(int **)(iVar7 + 4) = piVar8;
          *piVar8 = iVar7;
          piVar8[1] = (int)(param_1 + 2);
          param_1[2] = (int)piVar8;
          *(char *)((int)param_1 + 0x17) = *(char *)((int)param_1 + 0x17) + '\x01';
          iVar7 = protocol_port_get_time();
          piVar8[7] = iVar7;
        }
        if ((code *)piVar8[9] != (code *)0x0) {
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
      piVar9 = (int *)piVar9[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 7));
  }
  return 0;
}


