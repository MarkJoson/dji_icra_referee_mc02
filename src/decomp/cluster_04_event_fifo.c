/* Cluster: event_fifo
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0043c4c0_fifo_s_destroy BYTES=787 SHA256=f4512bd1487d59ec83e8d62778b8e9069e9e623872f3fcb9ca9917703f03c3b3 ===== */
/* 0043c4c0 fifo_s_destroy */
/* Renamed: param_1 -> p_fifo */

void fifo_s_destroy(int_u *p_fifo)

{
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x74);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*p_fifo == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x75);
  }
  if ((void *)*p_fifo != (void *)0x0) {
    free((void *)*p_fifo);
    free(p_fifo);
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043c4c0_fifo_s_destroy ===== */
/* ===== UNIT BEGIN 0043c54c_fifo_s_init BYTES=1243 SHA256=0f33d7a61a84720529fb755dd57e70cb0c9369468b3fac7f7192574e8f2ea447 ===== */
/* 0043c54c fifo_s_init */
/* Renamed: param_1 -> p_fifo, param_2 -> buf, param_3 -> size */

undefined4 fifo_s_init(int_u *p_fifo,int buf,int size)

{
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x8f);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (buf == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x90);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (size != 0) {
    *p_fifo = buf;
    p_fifo[4] = buf;
    p_fifo[5] = buf;
    p_fifo[1] = buf + size + -1;
    p_fifo[2] = size;
    p_fifo[3] = 0;
    pthread_mutex_init((pthread_mutex_t *)(p_fifo + 6),(pthread_mutexattr_t *)0x0);
    return 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x91);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043c54c_fifo_s_init ===== */
/* ===== UNIT BEGIN 0043c600_fifo_s_create BYTES=727 SHA256=f1032c4353e793c12f9e9831d04cf5646e3400e10adc19b35f669c5cfcb18b3f ===== */
/* 0043c600 fifo_s_create */
/* Renamed: param_1 -> size, __ptr -> p_fifo, pvVar1 -> buf */

void * fifo_s_create(size_t size)

{
  void *p_fifo;
  void *buf;
  
  if (size == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x4e);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  p_fifo = malloc(0x30);
  if (p_fifo == (void *)0x0) {
    p_fifo = (void *)0x0;
  }
  else {
    buf = malloc(size);
    if (buf == (void *)0x0) {
      free(p_fifo);
      p_fifo = (void *)0x0;
    }
    else {
      fifo_s_init(p_fifo,buf,size);
    }
  }
  return p_fifo;
}



/* ===== UNIT END 0043c600_fifo_s_create ===== */
/* ===== UNIT BEGIN 0043c694_fifo_s_put BYTES=1067 SHA256=db6e55375becf2960c9846f0d26ec4fb03d8a1c451e4219d20392699270bdc8d ===== */
/* 0043c694 fifo_s_put */
/* Renamed: param_1 -> p_fifo, param_2 -> byte_value, uVar1 -> rc, __mutex -> mutex */

undefined4 fifo_s_put(undefined4 *p_fifo,undefined1 byte_value)

{
  undefined4 rc;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0xb0);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  mutex = (pthread_mutex_t *)(p_fifo + 6);
  if (p_fifo[2] == 0) {
    rc = 0xffffffff;
  }
  else {
    pthread_mutex_lock(mutex);
    if (p_fifo[2] == 0) {
      pthread_mutex_unlock(mutex);
      rc = 0xffffffff;
    }
    else {
      if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
        p_fifo[5] = *p_fifo;
      }
      *(undefined1 *)p_fifo[5] = byte_value;
      p_fifo[5] = p_fifo[5] + 1;
      p_fifo[2] = p_fifo[2] + -1;
      p_fifo[3] = p_fifo[3] + 1;
      pthread_mutex_unlock(mutex);
      rc = 0;
    }
  }
  return rc;
}



/* ===== UNIT END 0043c694_fifo_s_put ===== */
/* ===== UNIT BEGIN 0043c798_fifo_s_puts BYTES=1582 SHA256=e8a67c94ad199344de13ff80cf35ab161132ad1d9cb3f7e93efc4a9b2005128a ===== */
/* 0043c798 fifo_s_puts */
/* Renamed: param_1 -> p_fifo, param_2 -> p_src, param_3 -> len, __dest -> p_dst, sVar1 -> avail, __n -> n, __mutex -> mutex */

size_t fifo_s_puts(int_u *p_fifo,void *p_src,size_t len)

{
  void *p_dst;
  size_t avail;
  size_t n;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0xdd);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_src == (void *)0x0) {
    n = 0xffffffff;
  }
  else {
    mutex = (pthread_mutex_t *)(p_fifo + 6);
    n = 0;
    if (p_fifo[2] != 0) {
      pthread_mutex_lock(mutex);
      avail = p_fifo[2];
      if (avail == 0) {
        pthread_mutex_unlock(mutex);
        n = avail;
      }
      else {
        if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
          p_fifo[5] = *p_fifo;
        }
        n = len;
        if ((int)avail < (int)len) {
          n = avail;
        }
        p_dst = (void *)p_fifo[5];
        avail = (p_fifo[1] - (int)p_dst) + 1;
        if ((int)avail < (int)n) {
          memcpy(p_dst,p_src,avail);
          memcpy((void *)*p_fifo,(void *)((int)p_src + avail),n - avail);
          p_fifo[5] = *p_fifo + (n - avail);
        }
        else {
          memcpy(p_dst,p_src,n);
          p_fifo[5] = p_fifo[5] + n;
        }
        p_fifo[2] = p_fifo[2] - n;
        p_fifo[3] = p_fifo[3] + n;
        pthread_mutex_unlock(mutex);
      }
    }
  }
  return n;
}



/* ===== UNIT END 0043c798_fifo_s_puts ===== */
/* ===== UNIT BEGIN 0043c914_fifo_s_puts_noprotect BYTES=1289 SHA256=37c997f8f4d36970ba6ece3d9104af1db3b8fa2735a5f549d956fe378303fb85 ===== */
/* 0043c914 fifo_s_puts_noprotect */
/* Renamed: param_1 -> p_fifo, param_2 -> p_src, param_3 -> len, __n -> n, __dest -> p_dst, __n_00 -> wrap_len */

size_t fifo_s_puts_noprotect(int_u *p_fifo,void *p_src,size_t len)

{
  size_t n;
  void *p_dst;
  size_t wrap_len;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x11a);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_src == (void *)0x0) {
    n = 0xffffffff;
  }
  else {
    n = p_fifo[2];
    if (n != 0) {
      if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
        p_fifo[5] = *p_fifo;
      }
      if ((int)n < (int)len) {
        len = n;
      }
      n = len;
      p_dst = (void *)p_fifo[5];
      wrap_len = (p_fifo[1] - (int)p_dst) + 1;
      if ((int)wrap_len < (int)n) {
        memcpy(p_dst,p_src,wrap_len);
        memcpy((void *)*p_fifo,(void *)((int)p_src + wrap_len),n - wrap_len);
        p_fifo[5] = *p_fifo + (n - wrap_len);
      }
      else {
        memcpy(p_dst,p_src,n);
        p_fifo[5] = p_fifo[5] + n;
      }
      p_fifo[2] = p_fifo[2] - n;
      p_fifo[3] = p_fifo[3] + n;
    }
  }
  return n;
}



/* ===== UNIT END 0043c914_fifo_s_puts_noprotect ===== */
/* ===== UNIT BEGIN 0043ca54_fifo_s_get BYTES=898 SHA256=147002bd6561c87fc62938066468ddb6d7b5af83e7f9b37cacca391a344e26f1 ===== */
/* 0043ca54 fifo_s_get */
/* Renamed: param_1 -> p_fifo, iVar1 -> byte_value */

int fifo_s_get(undefined4 *p_fifo)

{
  int byte_value;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x14b);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  byte_value = 0;
  if (p_fifo[3] != 0) {
    pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 6));
    if (p_fifo[3] != 0) {
      if ((uint)p_fifo[1] < (uint)p_fifo[4]) {
        p_fifo[4] = *p_fifo;
      }
      byte_value = (int)*(char *)p_fifo[4];
      p_fifo[4] = (char *)p_fifo[4] + 1;
      p_fifo[3] = p_fifo[3] + -1;
      p_fifo[2] = p_fifo[2] + 1;
    }
    pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 6));
  }
  return byte_value;
}



/* ===== UNIT END 0043ca54_fifo_s_get ===== */
/* ===== UNIT BEGIN 0043cb28_fifo_s_gets BYTES=1582 SHA256=6eaef4ca022f25a4c08ef715dfcd6815cab360f00b7408b883fd68362ee85bda ===== */
/* 0043cb28 fifo_s_gets */
/* Renamed: param_1 -> p_fifo, param_2 -> p_dst, param_3 -> len, __src -> p_src, sVar1 -> avail, __n -> n, __mutex -> mutex */

size_t fifo_s_gets(int_u *p_fifo,void *p_dst,size_t len)

{
  void *p_src;
  size_t avail;
  size_t n;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x175);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_dst == (void *)0x0) {
    n = 0xffffffff;
  }
  else {
    mutex = (pthread_mutex_t *)(p_fifo + 6);
    n = 0;
    if (p_fifo[3] != 0) {
      pthread_mutex_lock(mutex);
      avail = p_fifo[3];
      if (avail == 0) {
        pthread_mutex_unlock(mutex);
        n = avail;
      }
      else {
        if ((uint)p_fifo[1] < (uint)p_fifo[4]) {
          p_fifo[4] = *p_fifo;
        }
        n = len;
        if ((int)avail < (int)len) {
          n = avail;
        }
        p_src = (void *)p_fifo[4];
        avail = (p_fifo[1] - (int)p_src) + 1;
        if ((int)avail < (int)n) {
          memcpy(p_dst,p_src,avail);
          memcpy((void *)((int)p_dst + avail),(void *)*p_fifo,n - avail);
          p_fifo[4] = *p_fifo + (n - avail);
        }
        else {
          memcpy(p_dst,p_src,n);
          p_fifo[4] = p_fifo[4] + n;
        }
        p_fifo[2] = p_fifo[2] + n;
        p_fifo[3] = p_fifo[3] - n;
        pthread_mutex_unlock(mutex);
      }
    }
  }
  return n;
}



/* ===== UNIT END 0043cb28_fifo_s_gets ===== */
/* ===== UNIT BEGIN 0043cca4_fifo_s_gets_noprotect BYTES=1297 SHA256=4639dffc7bfcd358b53157377b9e7a1ecc1aefdd860f8d1f6b228a8cf91773cd ===== */
/* 0043cca4 fifo_s_gets_noprotect */
/* Renamed: param_1 -> p_fifo, param_2 -> p_dst, param_3 -> len, __n -> n, pvVar1 -> p_src, __n_00 -> wrap_len */

size_t fifo_s_gets_noprotect(int_u *p_fifo,void *p_dst,size_t len)

{
  size_t n;
  void *p_src;
  size_t wrap_len;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x1b0);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_dst == (void *)0x0) {
    n = 0xffffffff;
  }
  else {
    n = p_fifo[3];
    if (n != 0) {
      if ((uint)p_fifo[1] < (uint)p_fifo[4]) {
        p_fifo[4] = *p_fifo;
      }
      if ((int)n < (int)len) {
        len = n;
      }
      n = len;
      p_src = (void *)p_fifo[4];
      wrap_len = (p_fifo[1] - (int)p_src) + 1;
      if ((int)wrap_len < (int)n) {
        p_src = memcpy(p_dst,p_src,wrap_len);
        memcpy((void *)((int)p_src + wrap_len),(void *)*p_fifo,n - wrap_len);
        p_fifo[4] = *p_fifo + (n - wrap_len);
      }
      else {
        memcpy(p_dst,p_src,n);
        p_fifo[4] = p_fifo[4] + n;
      }
      p_fifo[2] = p_fifo[2] + n;
      p_fifo[3] = p_fifo[3] - n;
    }
  }
  return n;
}



/* ===== UNIT END 0043cca4_fifo_s_gets_noprotect ===== */
/* ===== UNIT BEGIN 0043cddc_fifo_s_preread BYTES=730 SHA256=b644f52a3e271306e670c5ca76f1dfc82092568a30156bfb73d1e4ef09d27741 ===== */
/* 0043cddc fifo_s_preread */
/* Renamed: param_1 -> p_fifo, param_2 -> offset, iVar1 -> byte_value, pcVar2 -> pos */

int fifo_s_preread(int_u *p_fifo,int offset)

{
  int byte_value;
  char *pos;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x1e2);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  byte_value = 0;
  if (offset <= p_fifo[3]) {
    pos = (char *)(p_fifo[4] + offset);
    if ((char *)p_fifo[1] < pos) {
      pos = pos + *p_fifo + (-1 - p_fifo[1]);
    }
    byte_value = (int)*pos;
  }
  return byte_value;
}



/* ===== UNIT END 0043cddc_fifo_s_preread ===== */
/* ===== UNIT BEGIN 0043ce5c_fifo_s_prereads BYTES=1649 SHA256=56ce8b4d4024fc1a2e130e3bd57c13175e0c75919eabdaf7121c429ef91c01fb ===== */
/* 0043ce5c fifo_s_prereads */
/* Renamed: param_1 -> p_fifo, param_2 -> p_dst, param_3 -> offset, param_4 -> len, iVar1 -> used, sVar2 -> n, __src -> p_src, __n -> copy_len ... */

size_t fifo_s_prereads(int_u *p_fifo,void *p_dst,int offset,size_t len)

{
  int used;
  size_t n;
  void *p_src;
  size_t copy_len;
  pthread_mutex_t *mutex;
  void *buf_end;
  size_t first_len;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x200);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (((p_dst == (void *)0x0) || (p_fifo[3] == 0)) || (p_fifo[3] <= offset)) {
    n = 0xffffffff;
  }
  else {
    mutex = (pthread_mutex_t *)(p_fifo + 6);
    pthread_mutex_lock(mutex);
    used = p_fifo[3];
    if ((used == 0) || (used <= offset)) {
      pthread_mutex_unlock(mutex);
      n = 0xffffffff;
    }
    else {
      buf_end = (void *)p_fifo[1];
      p_src = (void *)(p_fifo[4] + offset);
      if (buf_end < p_src) {
        p_src = (void *)((int)p_src + *p_fifo + (-1 - (int)buf_end));
      }
      n = used - offset;
      if ((int)len < used - offset) {
        n = len;
      }
      first_len = (int)buf_end + (1 - (int)p_src);
      copy_len = n;
      if ((int)first_len < (int)n) {
        memcpy(p_dst,p_src,first_len);
        p_src = (void *)*p_fifo;
        p_dst = (void *)((int)p_dst + first_len);
        copy_len = n - first_len;
      }
      memcpy(p_dst,p_src,copy_len);
      pthread_mutex_unlock(mutex);
    }
  }
  return n;
}



/* ===== UNIT END 0043ce5c_fifo_s_prereads ===== */
/* ===== UNIT BEGIN 0043cfa4_fifo_s_isempty BYTES=422 SHA256=3bd19fcad004ccddad9897fe916726a63eebf5257a109d7b6f3b43126a624936 ===== */
/* 0043cfa4 fifo_s_isempty */
/* Renamed: param_1 -> p_fifo */

bool fifo_s_isempty(int p_fifo)

{
  if (p_fifo != 0) {
    return *(int_u *)(p_fifo + 0xc) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x240);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043cfa4_fifo_s_isempty ===== */
/* ===== UNIT BEGIN 0043cfdc_fifo_s_isfull BYTES=418 SHA256=9ffa29697970e7814eda4ba761d10fde5b434f6911a7a052fa8a19ae2f341898 ===== */
/* 0043cfdc fifo_s_isfull */
/* Renamed: param_1 -> p_fifo */

bool fifo_s_isfull(int p_fifo)

{
  if (p_fifo != 0) {
    return *(int_u *)(p_fifo + 8) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x253);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043cfdc_fifo_s_isfull ===== */
/* ===== UNIT BEGIN 0043d014_fifo_s_used BYTES=422 SHA256=e05caaf11369f0150f8718539174b0395e863902ab1ba83c2523404fc65e36e4 ===== */
/* 0043d014 fifo_s_used */
/* Renamed: param_1 -> p_fifo */

undefined4 fifo_s_used(int p_fifo)

{
  if (p_fifo != 0) {
    return *(undefined4 *)(p_fifo + 0xc);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x265);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d014_fifo_s_used ===== */
/* ===== UNIT BEGIN 0043d04c_fifo_s_free BYTES=420 SHA256=b2344f7866800727df9ea131b9fdb11f6ff35fa0b5a22baf57ff0d1ce3d30f09 ===== */
/* 0043d04c fifo_s_free */
/* Renamed: param_1 -> p_fifo */

undefined4 fifo_s_free(int p_fifo)

{
  if (p_fifo != 0) {
    return *(undefined4 *)(p_fifo + 8);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x277);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d04c_fifo_s_free ===== */
/* ===== UNIT BEGIN 0043d084_fifo_s_flush BYTES=671 SHA256=7158744ef6ac3cd314118855599944a1f24deeb0057fd547ba560d59d0d0c2ce ===== */
/* 0043d084 fifo_s_flush */
/* Renamed: param_1 -> p_fifo, iVar1 -> base */

void fifo_s_flush(int_u *p_fifo)

{
  int base;
  
  if (p_fifo != (int_u *)0x0) {
    pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 6));
    base = *p_fifo;
    p_fifo[2] = (p_fifo[1] - base) + 1;
    p_fifo[3] = 0;
    p_fifo[4] = base;
    p_fifo[5] = base;
    pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 6));
    return;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x288);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d084_fifo_s_flush ===== */
/* ===== UNIT BEGIN 0043d100_fifo_s_discard BYTES=900 SHA256=6592d4f29c717dfe4db5ed73b568979195b58ad81b40930c20777f37c9cb4c2b ===== */
/* 0043d100 fifo_s_discard */
/* Renamed: param_1 -> p_fifo, param_2 -> count, uVar1 -> read_pos, iVar2 -> used */

int fifo_s_discard(int_u *p_fifo,int count)

{
  uint read_pos;
  int used;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x296);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 6));
  used = p_fifo[3];
  if (used < count) {
    count = used;
  }
  read_pos = p_fifo[4] + count;
  if ((uint)p_fifo[1] < read_pos) {
    read_pos = *p_fifo + (read_pos - p_fifo[1]) + -1;
  }
  p_fifo[4] = read_pos;
  p_fifo[3] = used - count;
  p_fifo[2] = p_fifo[2] + count;
  pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 6));
  return count;
}



/* ===== UNIT END 0043d100_fifo_s_discard ===== */
/* ===== UNIT BEGIN 004415d0_FUN_004415d0 BYTES=904 SHA256=30786afefa0a4c01b699a3cd2b9ca92bfe7cf9c7e7787ef405f7fc0b8e358bd3 ===== */
/* 004415d0 event_find (was FUN_004415d0) */

#define k_heap_base 0x4a2000u /* lowest valid heap address (diagnostic range check) */
#define k_heap_end 0x18b0000u /* end of the valid heap range */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
int event_find(int event_id) __asm__("FUN_004415d0");
int event_find(int event_id)

{
  int_u *p_node;

  /* Walk the global subscriber list looking for the node whose [1] field is event_id. */
  p_node = (int_u *)p_event_subscriber_list;
  while (p_node != (int_u *)0x0) {
    int next_node;
    if ((unsigned)p_node - k_heap_base >= k_heap_end - k_heap_base) {
      if (!rm_quiet) dbgv("badnode",(unsigned)p_node);
      if (!rm_quiet) dbgv("b0",(unsigned)*p_node); if (!rm_quiet) dbgv("b1",(unsigned)p_node[1]);
    }
    if (p_node[1] == event_id) break;
    next_node = *p_node;
    p_node = (int_u *)next_node;
  }
  return (int)p_node;
}

/* ===== UNIT END 004415d0_FUN_004415d0 ===== */
/* ===== UNIT BEGIN 00441608_FUN_00441608 BYTES=2024 SHA256=779fd1d2053d013e9c8348953b877c29d9c3e02731717e5e1f0eae1e1027b05f ===== */
extern void dbgv(const char*,unsigned);
/* 00441608 FUN_00441608 */

#define k_event_err_null_out 0xfffffffe /* -2: null output pointer */
#define k_event_err_nomem 0xffffffff /* -1: allocation failure */
#define k_event_node_size 0x28 /* subscriber node bytes */
#define k_event_mutex_size 0x18 /* embedded mutex allocation bytes */
#define k_event_pool_align_add 0x17U /* pool size rounding addend */
#define k_event_pool_align_mask 0xfffffffc /* 4-byte pool alignment mask */

undefined4 event_create(int_u *out_node,undefined4 event_id,int msg_size) __asm__("FUN_00441608");
undefined4 event_create(int_u *out_node,undefined4 event_id,int msg_size)

{

  int found_node;
  undefined4 *p_sub;
  pthread_mutex_t *p_mutex;
  undefined4 rc;
  
  if (out_node == (int_u *)0x0) {
    return k_event_err_null_out;
  }
  /* Create a subscriber node for event_id unless one already exists; pool size is rounded up to 4 bytes. */
  pthread_mutex_lock((pthread_mutex_t *)&g_event_subscriber_mutex);
  found_node = event_find(event_id);
  if (found_node == 0) {
    p_sub = (undefined4 *)heap_malloc(k_event_node_size);
    if (p_sub != (undefined4 *)0x0) {
      p_mutex = (pthread_mutex_t *)heap_malloc(k_event_mutex_size);
      p_sub[9] = &p_mutex->__data;
      if (p_mutex != (pthread_mutex_t *)0x0) {
        pthread_mutex_init(p_mutex,(pthread_mutexattr_t *)0x0);
        MemPoolInit(p_sub + 7,0,0,msg_size + k_event_pool_align_add & k_event_pool_align_mask);
        p_sub[1] = event_id;
        p_sub[3] = 0;
        p_sub[4] = 0;
        p_sub[2] = msg_size;
        p_sub[6] = 0;
        *p_sub = p_event_subscriber_list;
        p_event_subscriber_list = p_sub;
        *out_node = (int)p_sub;
        goto LAB_004416e4;
      }
      heap_free(p_sub);
    }
    pthread_mutex_unlock((pthread_mutex_t *)&g_event_subscriber_mutex);
    rc = k_event_err_nomem;
  }
  else {
    *out_node = found_node;
LAB_004416e4:
    pthread_mutex_unlock((pthread_mutex_t *)&g_event_subscriber_mutex);
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 00441608_FUN_00441608 ===== */
/* ===== UNIT BEGIN 0044171c_event_subscriber_init BYTES=751 SHA256=d06accf69345fa34922c1b48535d404594296c73c9642573126f89785e9f18ee ===== */
/* 0044171c event_subscriber_init */

#define k_event_mutex_size 0x18 /* embedded mutex allocation bytes */
#define k_event_err_nomem 0xffffffff /* -1: allocation failure */

undefined4 event_subscriber_init(undefined4 *subscriber,undefined4 mode)

{
  pthread_mutex_t *p_mutex;
  undefined4 rc;
  
  /* Zero the subscriber header, store the mode at [2], and allocate its mutex at [4]. */
  *subscriber = 0;
  subscriber[1] = 0;
  subscriber[2] = mode;
  subscriber[3] = 0;
  p_mutex = (pthread_mutex_t *)heap_malloc(k_event_mutex_size);
  subscriber[4] = &p_mutex->__data;
  if (p_mutex == (pthread_mutex_t *)0x0) {
    rc = k_event_err_nomem;
  }
  else {
    pthread_mutex_init(p_mutex,(pthread_mutexattr_t *)0x0);
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 0044171c_event_subscriber_init ===== */
/* ===== UNIT BEGIN 00441774_event_subscribe BYTES=5426 SHA256=0798a81026f32612eac03e462dc7998a1de65362ac70e790ee7a825b44663619 ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 00441774 event_subscribe */

/* Event subscriber context offsets (shared with event_msg_process/event_unsubscribe). */
#define k_subscriber_mode_off 0x8 /* delivery mode word */
#define k_subscriber_list_off 0xc /* subscription entry list head */
/* Event node layout offsets (shared with event_create/event_publish/event_unsubscribe). */
#define k_event_node_pool_want_off 0xc /* target pool block count */
#define k_event_node_pool_have_off 0x10 /* currently pooled block count */
#define k_event_node_sub_cnt_off 0x14 /* registered subscriber count */
#define k_event_node_sublist_off 0x18 /* subscriber link list head */
#define k_event_node_mutex_off 0x24 /* embedded pthread mutex pointer */
#define k_event_sub_link_size 8 /* event-node subscriber link bytes */
#define k_event_sub_entry_size 0xc /* subscriber-side subscription entry bytes */
#define k_event_msg_hdr_size 0x14 /* per-delivery message header bytes */
#define k_event_mode_queued 0 /* mode 0: pooled packets, drained by event_msg_process */
#define k_event_mode_direct 1 /* mode 1: preallocated per-subscription message buffer */
#define k_event_err_nomem 0xffffffff /* -1: allocation failure */

undefined4
event_subscribe(int subscriber,undefined4 event_id,int msg_size,int pool_blocks,undefined4 callback)

{

  undefined4 *p_sub_link; /* event-node link holding the subscriber pointer (was puVar1) */
  undefined4 *p_sub_entry; /* subscriber-side subscription entry (was puVar2) */
  int p_msg_buf; /* direct-mode message buffer (was iVar3) */
  pthread_mutex_t *p_mutex; /* event-node mutex (was __mutex) */
  unsigned char __pad16[16]; unsigned char __frame[16];
#define event_node (*( int (*)[2] )( __frame + 0 )) /* event node handle slot (was local_28) */
  event_node[0] = event_find(event_id);
  if ((event_node[0] != 0) || (event_create(event_node,event_id,msg_size), event_node[0] != 0)) {
    if (event_node[0] == 0) {
      return 0;
    }
    p_mutex = *(pthread_mutex_t **)(event_node[0] + k_event_node_mutex_off);
    p_sub_link = (undefined4 *)heap_malloc(k_event_sub_link_size);
    if (p_sub_link != (undefined4 *)0x0) {
      *p_sub_link = 0;
      p_sub_link[1] = subscriber;
      p_sub_entry = (undefined4 *)heap_malloc(k_event_sub_entry_size);
      { unsigned rv, rra; __asm__ volatile("move %0,$2":"=r"(rv)); __asm__ volatile("move %0,$31":"=r"(rra));
        if (!rm_quiet) dbgv("p2_v0",rv); if (!rm_quiet) dbgv("p2_ra",rra); }
      if (p_sub_entry != (undefined4 *)0x0) {
        *p_sub_entry = 0;
        p_sub_entry[1] = event_id;
        { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv));
          if ((unsigned)(uintptr_t)p_sub_entry - spv < 0x300u) {
            if (!rm_quiet) dbgv("p2_stack",(unsigned)(uintptr_t)p_sub_entry); if (!rm_quiet) dbgv("p2_sp",spv);
            if (!rm_quiet) dbgv("p2_slot",(unsigned)(uintptr_t)&p_sub_entry); if (!rm_quiet) dbgv("p2_s8",(unsigned)({unsigned x; __asm__ volatile("move %0,$30":"=r"(x)); x;})); if (!rm_quiet) dbgv("p2_id",(unsigned)event_id);
          } }
        if (*(int_u *)(subscriber + k_subscriber_mode_off) == k_event_mode_queued) {
          p_sub_entry[2] = callback;
          *p_sub_entry = *(undefined4 *)(subscriber + k_subscriber_list_off);
          *(undefined4 **)(subscriber + k_subscriber_list_off) = p_sub_entry;
          pthread_mutex_lock(p_mutex);
          if (pool_blocks != 0) {
            *(int_u *)(event_node[0] + k_event_node_pool_want_off) = *(int_u *)(event_node[0] + k_event_node_pool_want_off) + pool_blocks;
          }
          *p_sub_link = *(undefined4 *)(event_node[0] + k_event_node_sublist_off);
          *(undefined4 **)(event_node[0] + k_event_node_sublist_off) = p_sub_link;
          *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) = *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) + 1;
          pthread_mutex_unlock(p_mutex);
          { unsigned s8v; unsigned long rv2; __asm__ volatile("move %0,$30":"=r"(s8v)); rv2=*(volatile unsigned long *)(s8v+604); if (!rm_quiet) dbgv("ret_chk",(unsigned)rv2); }
          return 0;
        }
        if (*(int_u *)(subscriber + k_subscriber_mode_off) == k_event_mode_direct) {
          p_msg_buf = heap_malloc(msg_size + k_event_msg_hdr_size);
          p_sub_entry[2] = p_msg_buf;
          if (p_msg_buf == 0) {
            return k_event_err_nomem;
          }
          *p_sub_entry = *(undefined4 *)(subscriber + k_subscriber_list_off);
          *(undefined4 **)(subscriber + k_subscriber_list_off) = p_sub_entry;
          pthread_mutex_lock(p_mutex);
          *p_sub_link = *(undefined4 *)(event_node[0] + k_event_node_sublist_off);
          *(undefined4 **)(event_node[0] + k_event_node_sublist_off) = p_sub_link;
          *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) = *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) + 1;
          *(int_u *)(event_node[0] + k_event_node_pool_have_off) = *(int_u *)(event_node[0] + k_event_node_pool_have_off) + 1;
          *(int_u *)(event_node[0] + k_event_node_pool_want_off) = *(int_u *)(event_node[0] + k_event_node_pool_want_off) + 1;
          pthread_mutex_unlock(p_mutex);
        }
        return 0;
      }
    }
  }
  { unsigned s8v; unsigned long rv2; __asm__ volatile("move %0,$30":"=r"(s8v)); rv2=*(volatile unsigned long *)(s8v+604); if (!rm_quiet) dbgv("ret_chk",(unsigned)rv2); }
  return k_event_err_nomem;
}



/* ===== UNIT END 00441774_event_subscribe ===== */
/* ===== UNIT BEGIN 00441954_event_unsubscribe BYTES=1738 SHA256=0a8b1691dc95fe3bacdfd48fd36fdd22e5d3d8b3a8ed52ff89d071460e3b6c3e ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 00441954 event_unsubscribe */

#define k_event_err_not_found 0xfffffffd /* -3: no subscriber node for event */
#define k_event_err_not_subscribed 0xfffffffc /* -4: subscription entry not found */

undefined4 event_unsubscribe(int subscriber,int event_id)

{
  int found_node;
  int_u *p_entry;
  undefined4 rc;
  int_u *p_link;
  int next_entry;
  pthread_mutex_t *p_mutex;
  
  /* Drop the user entry from its own context list, then from the matching subscriber node list. */
  found_node = event_find(event_id);
  if (found_node == 0) {
    rc = k_event_err_not_found;
  }
  else {
    p_link = (int_u *)(subscriber + 0xc);
    while (p_entry = (int_u *)*p_link, p_entry != (int_u *)0x0) {
      if (p_entry[1] == event_id) {
        if (*(int_u *)(subscriber + 8) == 1) {
          heap_free(p_entry[2]);
        }
        next_entry = *(int_u *)*p_link;
        if (!rm_quiet) dbgv("sub_unf",(unsigned)p_entry);
        heap_free(p_entry);
        *p_link = next_entry;
        break;
      }
      p_link = p_entry;
    }
    p_mutex = *(pthread_mutex_t **)(found_node + 0x24);
    pthread_mutex_lock(p_mutex);
    p_link = (int_u *)(found_node + 0x18);
    while (p_entry = (int_u *)*p_link, p_entry != (int_u *)0x0) {
      if (p_entry[1] == subscriber) {
        next_entry = *p_entry;
        if (!rm_quiet) dbgv("sub_unf",(unsigned)p_entry);
        heap_free(p_entry);
        *p_link = next_entry;
        *(int_u *)(found_node + 0x14) = *(int_u *)(found_node + 0x14) + -1;
        rc = 0;
        goto LAB_00441a4c;
      }
      p_link = p_entry;
    }
    rc = k_event_err_not_subscribed;
LAB_00441a4c:
    pthread_mutex_unlock(p_mutex);
  }
  return rc;
}



/* ===== UNIT END 00441954_event_unsubscribe ===== */
/* ===== UNIT BEGIN 00441a80_event_publisher_init BYTES=777 SHA256=8ff46e8455e048d6c29686791a30c93c9ada7aeabfc2c77f6bd6e617658db40e ===== */
/* 00441a80 event_publisher_init */

int event_publisher_init(int_u *out_node,undefined4 event_id,undefined4 msg_size)

{
  int rc;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define found_slot (*( int (*)[2] )( __frame + 0 ))
#define event_id_copy (*( undefined4 * )( __frame + 8 ))
#define msg_size_copy (*( undefined4 * )( __frame + 12 ))

  event_id_copy = event_id;
  msg_size_copy = msg_size;
  /* Reuse an existing subscriber node for event_id or create one, then return it via out_node. */
  found_slot[0] = event_find(event_id);
  if (found_slot[0] == 0) {
    rc = event_create(found_slot,event_id_copy,msg_size_copy);
    if (rc == 0) {
      *out_node = found_slot[0];
    }
  }
  else {
    *out_node = found_slot[0];
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 00441a80_event_publisher_init ===== */
/* ===== UNIT BEGIN 00441ae8_event_publish BYTES=4905 SHA256=b8d54d8a185f0e63aafcd3400ba719abcd287b6ded18f9365928fa198c367d6b ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
#include <stdlib.h>
/* 00441ae8 event_publish */

#define k_event_err_null 0xfffffffe /* -2: null handle or payload */
#define k_event_err_too_big 0xfffffffb /* -5: payload exceeds subscriber capacity */
#define k_event_err_nomem 0xffffffff /* -1: packet pool exhausted */
#define k_event_pool_align_add 0x17U /* pool size rounding addend */
#define k_heap_hi_limit 0x10000000u /* upper sanity bound for heap pointers */
#define k_heap_lo_limit 0x10000u /* lower sanity bound for heap pointers */

undefined4 event_publish(int_u *sub_handle,void *payload,size_t payload_len)

{
  undefined4 rc;
  undefined4 *p_pkt;
  int scratch;
  int_u *p_event_ref;
  int_u *p_ctx;
  int_u *p_entry;
  int grow_count;
  pthread_mutex_t *p_mutex;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define now_ts (*( timeval * )( __frame + 0 ))
  /* Publishing is disabled in this build (unconditional early return). */
  if (1) return 0;
  now_ts.tv_sec = 0;
  now_ts.tv_usec = 0;
  gettimeofday(&now_ts,(__timezone_ptr_t)0x0);
  rc = k_event_err_null;
  if (sub_handle != (int_u *)0x0) {
    if (*(int_u *)(*sub_handle + 8) < (int)payload_len) {
      rc = k_event_err_too_big;
    }
    else {
      if (payload != (void *)0x0) {
        p_entry = *(int_u **)(*sub_handle + 0x18);
        rc = 0;
        if (p_entry != (int_u *)0x0) {
          do {
            p_ctx = (int_u *)p_entry[1];
            if (p_ctx[2] == 0) {
              p_mutex = *(pthread_mutex_t **)(*sub_handle + 0x24);
              pthread_mutex_lock(p_mutex);
              p_pkt = (undefined4 *)MemGetBlk(*sub_handle + 0x1c);
              if (p_pkt == (undefined4 *)0x0) {
                scratch = *sub_handle;
                grow_count = *(int_u *)(scratch + 0xc) - *(int_u *)(scratch + 0x10);
                if (*(int_u *)(scratch + 0x10) < *(int_u *)(scratch + 0xc)) {
                  if (2 < grow_count) {
                    grow_count = 2;
                  }
                  scratch = heap_malloc((*(int_u *)(scratch + 8) + k_event_pool_align_add & 0xfffffffc) * grow_count);
                  if (scratch != 0) {
                    MemAddBlksToPool(*sub_handle + 0x1c,scratch,grow_count);
                    *(int_u *)(*sub_handle + 0x10) = *(int_u *)(*sub_handle + 0x10) + grow_count;
                    p_pkt = (undefined4 *)MemGetBlk(*sub_handle + 0x1c);
                  }
                }
              }
              pthread_mutex_unlock(p_mutex);
              if (p_pkt == (undefined4 *)0x0) {
                rc = k_event_err_nomem;
              }
              else {
                memcpy(p_pkt + 5,payload,payload_len);
                scratch = *sub_handle;
                *p_pkt = 0;
                p_pkt[1] = scratch;
                p_pkt[4] = payload_len;
                p_pkt[2] = now_ts.tv_sec;
                p_pkt[3] = now_ts.tv_usec;
                p_mutex = (pthread_mutex_t *)p_ctx[4];
                pthread_mutex_lock(p_mutex);
                if ((uint)*p_ctx >= k_heap_hi_limit || ((uint)*p_ctx < k_heap_lo_limit)) {
                  if (!rm_quiet) dbgv("pub_badhead",(unsigned)*p_ctx); if (!rm_quiet) dbgv("pub_hsub",(unsigned)p_ctx);
                }
                if (*p_ctx == 0) {
                  *p_ctx = (int)p_pkt;
                }
                else {
                  if ((uint)p_ctx[1] >= k_heap_hi_limit || ((uint)p_ctx[1] < k_heap_lo_limit)) {
                    if (!rm_quiet) dbgv("pub_badtail",(unsigned)p_ctx[1]); if (!rm_quiet) dbgv("pub_tsub",(unsigned)p_ctx);
                  }
                  *(undefined4 **)p_ctx[1] = p_pkt;
                }
                p_ctx[1] = (int)p_pkt;
LAB_00441d44:
                pthread_mutex_unlock(p_mutex);
              }
            }
            else {
              for (p_event_ref = (int_u *)p_ctx[3]; p_event_ref != (int_u *)0x0; p_event_ref = (int_u *)*p_event_ref) {
                if (p_event_ref[1] == *(int_u *)(*sub_handle + 4)) {
                  scratch = p_event_ref[2];
                  if (scratch == 0) {
                    rc = 0xfffffffc;
                    goto LAB_00441d58;
                  }
                  p_mutex = (pthread_mutex_t *)p_ctx[4];
                  pthread_mutex_lock(p_mutex);
                  memcpy((void *)(scratch + 0x14),payload,payload_len);
                  *(int_u *)(scratch + 4) = *sub_handle;
                  *(__time_t *)(scratch + 8) = now_ts.tv_sec;
                  *(__suseconds_t *)(scratch + 0xc) = now_ts.tv_usec;
                  goto LAB_00441d44;
                }
              }
              rc = 0xfffffffc;
            }
LAB_00441d58:
            p_entry = (int_u *)*p_entry;
            if (p_entry == (int_u *)0x0) {
              return rc;
            }
          } while( true );
        }
      }
      rc = k_event_err_null;
    }
  }
  return rc;
}



/* ===== UNIT END 00441ae8_event_publish ===== */
/* ===== UNIT BEGIN 00441dac_event_msg_process BYTES=1231 SHA256=7369e390366c6d385c0c1ddd74a5458c2435bf77e14f0a51414b275ba53534e2 ===== */
/* 00441dac event_msg_process */

void event_msg_process(undefined4 *sub_ctx)

{
  int_u *p_reg;
  undefined4 *p_pkt;
  pthread_mutex_t *p_mutex;
  code *callback;
  int event_id;
  undefined1 start_ts [12];
  
  /* Pop one packet, invoke the matching registered callback, then return the block to the pool. */
  do {
    p_mutex = (pthread_mutex_t *)sub_ctx[4];
    pthread_mutex_lock(p_mutex);
    p_pkt = (undefined4 *)*sub_ctx;
    if (p_pkt == (undefined4 *)0x0) {
      *sub_ctx = 0;
    }
    else {
      *sub_ctx = *p_pkt;
    }
    pthread_mutex_unlock(p_mutex);
    if (p_pkt == (undefined4 *)0x0) {
      return;
    }
    event_id = *(int_u *)(p_pkt[1] + 4);
    for (p_reg = (int_u *)sub_ctx[3]; p_reg != (int_u *)0x0; p_reg = (int_u *)*p_reg) {
      if (p_reg[1] == event_id) {
        callback = (code *)p_reg[2];
        if (callback != (code *)0x0) {
          get_systemtime(1,start_ts);
          (*callback)(event_id,p_pkt + 5,p_pkt[4],p_pkt + 2);
          get_timediff_us(1,start_ts);
        }
        break;
      }
    }
    p_mutex = *(pthread_mutex_t **)(p_pkt[1] + 0x24);
    pthread_mutex_lock(p_mutex);
    MemPutBlk(p_pkt[1] + 0x1c,p_pkt);
    pthread_mutex_unlock(p_mutex);
  } while( true );
}



/* ===== UNIT END 00441dac_event_msg_process ===== */
/* ===== UNIT BEGIN 00441ed4_event_msg_get_last BYTES=1361 SHA256=326fe66522e4084db4cd5fd1a9eef2aad19a3a01bf3e9df974c5d9bf0ed72283 ===== */
/* 00441ed4 event_msg_get_last */

#define k_event_err_null 0xfffffffe /* -2: null output buffer */
#define k_event_err_not_subscribed 0xfffffffc /* -4: subscription entry not found */
#define k_event_err_no_data 0xfffffffd /* -3: no message received yet */

undefined4 event_msg_get_last(int sub_ctx,int event_id,void *out_buf,undefined4 *out_time)

{
  int_u *p_reg;
  undefined4 rc;
  int pkt;
  pthread_mutex_t *p_mutex;
  
  /* Copy the most recent message for event_id and optionally its timestamp. */
  if (out_buf == (void *)0x0) {
    rc = k_event_err_null;
  }
  else {
    for (p_reg = *(int_u **)(sub_ctx + 0xc); p_reg != (int_u *)0x0; p_reg = (int_u *)*p_reg) {
      if (p_reg[1] == event_id) {
        pkt = p_reg[2];
        if (pkt == 0) {
          return k_event_err_not_subscribed;
        }
        if (*(int_u *)(pkt + 4) == 0) {
          return k_event_err_no_data;
        }
        p_mutex = *(pthread_mutex_t **)(sub_ctx + 0x10);
        pthread_mutex_lock(p_mutex);
        memcpy(out_buf,(void *)(pkt + 0x14),*(size_t *)(*(int_u *)(pkt + 4) + 8));
        if (out_time != (undefined4 *)0x0) {
          *out_time = *(undefined4 *)(pkt + 8);
          out_time[1] = *(undefined4 *)(pkt + 0xc);
        }
        pthread_mutex_unlock(p_mutex);
        return 0;
      }
    }
    rc = k_event_err_not_subscribed;
  }
  return rc;
}



/* ===== UNIT END 00441ed4_event_msg_get_last ===== */
/* ===== UNIT BEGIN 004437a0_FUN_004437a0 BYTES=2019 SHA256=d3bb8825ab4fcb3039bcec175155c679fa8e9f3262b16117f7f7d854be99f7d0 ===== */
#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 004437a0 FUN_004437a0 */

void stimer_thread(void) __asm__("FUN_004437a0");
void stimer_thread(void)

{
  undefined **p_exp_link;
  undefined **p_node;
  undefined **p_next;
  undefined *count_left;
  undefined4 *p_prev;
  
  /* Timer thread: expire active timers, then run callbacks from the expired list. */
  do {
    pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
    p_node = (undefined **)p_stimer_active_list;
    p_next = *(undefined ***)p_stimer_active_list;
    while (p_node != &p_stimer_active_list) {
      count_left = (undefined *)0x0;
      if (p_node[6] != (undefined *)0x0) {
        p_node[6] = p_node[6] + -1;
        count_left = p_node[6];
      }
      if (count_left == (undefined *)0x0) {
        *(undefined ***)(p_stimer_expired_list + 4) = p_node + 7;
        p_exp_link = p_node + 7;
        p_node[7] = p_stimer_expired_list;
        p_stimer_expired_list = (undefined *)p_exp_link;
        p_node[8] = (undefined *)&p_stimer_expired_list;
        if (*(char *)(p_node + 4) == '\0') {
          p_prev = (undefined4 *)p_node[1];
          *(undefined1 *)((int)p_node + 0x11) = 0;
          count_left = *p_node;
          *(undefined4 **)(count_left + 4) = p_prev;
          *p_prev = count_left;
        }
        else {
          p_node[6] = p_node[5];
        }
      }
      p_node = p_next;
      p_next = (undefined **)*p_next;
    }
    pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
    p_node = (undefined **)p_stimer_expired_list;
    p_next = *(undefined ***)p_stimer_expired_list;
    while (p_node != &p_stimer_expired_list) {
      if (CBK(p_node[2])) {
        (*(code *)p_node[2])(p_node + -7);
      }
      p_prev = (undefined4 *)p_node[1];
      count_left = *p_node;
      *(undefined4 **)(count_left + 4) = p_prev;
      *p_prev = count_left;
      p_node = p_next;
      p_next = (undefined **)*p_next;
    }
    usleep(g_stimer_thread_sleep_us);
  } while( true );
}



/* ===== UNIT END 004437a0_FUN_004437a0 ===== */
/* ===== UNIT BEGIN 004438dc_stimer_creat BYTES=1579 SHA256=5bf44bb84b827580f74524e71631f1a3601295a7f6696835e1915d7853c5b6b0 ===== */
/* 004438dc stimer_creat */

#define k_stimer_node_size 0x28 /* timer node bytes */
#define k_stimer_active_off 0x11 /* active-flag byte offset */

undefined4 *
stimer_creat(undefined4 name,uint period_ms,undefined1 reload,undefined4 timer_id,
            undefined4 callback)

{
  uint tick_ms;
  undefined4 *timer;
  int work;
  
  /* Allocate a timer (name/id/reload/callback), convert the period to ticks, and link it active. */
  timer = (undefined4 *)heap_malloc(k_stimer_node_size);
  if (timer == (undefined4 *)0x0) {
    timer = (undefined4 *)0x0;
  }
  else {
    if (g_stimer_thread_inited == 0) {
      g_stimer_thread_inited = 1;
      work = dbgv("pcreate",(unsigned)(stimer_thread)), pthread_create((pthread_t *)&g_stimer_thread,(pthread_attr_t *)0x0,stimer_thread,
                             (void *)0x0);
      if (work != 0) {
        return (undefined4 *)0x0;
      }
    }
    tick_ms = g_stimer_tick_ms;
    timer[2] = name;
    if (tick_ms == 0) {
      trap(0x1c00);
    }
    *(undefined1 *)((int)timer + k_stimer_active_off) = 1;
    timer[3] = timer_id;
    *(undefined1 *)(timer + 4) = reload;
    timer[9] = callback;
    work = period_ms / tick_ms + (uint)(period_ms % tick_ms != 0);
    timer[6] = work;
    timer[5] = work;
    pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
    *(undefined4 **)(p_stimer_active_list + 4) = timer;
    *timer = p_stimer_active_list;
    timer[1] = &p_stimer_active_list;
    p_stimer_active_list = (undefined *)timer;
    pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  }
  return timer;
}



/* ===== UNIT END 004438dc_stimer_creat ===== */
/* ===== UNIT BEGIN 00443a04_stimer_delete BYTES=416 SHA256=df1837dc04847400b23fe4ca90800974c86053a8562d9a55c6a54a21242e8291 ===== */
/* 00443a04 stimer_delete */

void stimer_delete(int_u *timer)

{
  int_u *p_prev;
  int next_node;
  
  if (timer == (int_u *)0x0) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
  p_prev = (int_u *)timer[1];
  next_node = *timer;
  *(int_u **)(next_node + 4) = p_prev;
  *p_prev = next_node;
  pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  heap_free(timer);
  return;
}



/* ===== UNIT END 00443a04_stimer_delete ===== */
/* ===== UNIT BEGIN 00443a6c_stimer_get_period_tick BYTES=253 SHA256=d1f54f4bec0f24fb460626a4fc55c2d08995e0b9c9a7d2d7169572db720a577e ===== */
/* 00443a6c stimer_get_period_tick */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

undefined4 stimer_get_period_tick(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_period_off);
}



/* ===== UNIT END 00443a6c_stimer_get_period_tick ===== */
/* ===== UNIT BEGIN 00443a88_stimer_get_period_ms BYTES=256 SHA256=c72dff935c72165992c4557b4b6a2cfca53afeec7fbbf3c56643995cee24df42 ===== */
/* 00443a88 stimer_get_period_ms */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

int stimer_get_period_ms(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return g_stimer_tick_ms * *(int_u *)(timer + k_stimer_period_off);
}



/* ===== UNIT END 00443a88_stimer_get_period_ms ===== */
/* ===== UNIT BEGIN 00443ab8_stimer_set_period_tick BYTES=263 SHA256=9bef400dafd4ab5ce50d0540df3e13432347e57a428950952f2c47a8a268f231 ===== */
/* 00443ab8 stimer_set_period_tick */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

void stimer_set_period_tick(int timer,undefined4 ticks)

{
  if (timer != 0) {
    *(undefined4 *)(timer + k_stimer_period_off) = ticks;
  }
  return;
}



/* ===== UNIT END 00443ab8_stimer_set_period_tick ===== */
/* ===== UNIT BEGIN 00443acc_stimer_set_period_ms BYTES=377 SHA256=049c546308c584ea74ff5387e7650e32511129d177cff113c8149ac9c91336d2 ===== */
/* 00443acc stimer_set_period_ms */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

void stimer_set_period_ms(int timer,uint period_ms)

{
  if (timer != 0) {
    if (g_stimer_tick_ms == 0) {
      trap(0x1c00);
    }
    *(uint *)(timer + k_stimer_period_off) = period_ms / g_stimer_tick_ms + (uint)(period_ms % g_stimer_tick_ms != 0);
  }
  return;
}



/* ===== UNIT END 00443acc_stimer_set_period_ms ===== */
/* ===== UNIT BEGIN 00443b04_stimer_get_expiry_tick BYTES=253 SHA256=b17775a2edf3987a77403eb3c8c80ac8ce6a286f3961638c3d6a5d3acf659e94 ===== */
/* 00443b04 stimer_get_expiry_tick */

#define k_stimer_expiry_off 0x18 /* expiry-in-ticks field offset */

undefined4 stimer_get_expiry_tick(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_expiry_off);
}



/* ===== UNIT END 00443b04_stimer_get_expiry_tick ===== */
/* ===== UNIT BEGIN 00443b20_stimer_get_expiry_ms BYTES=256 SHA256=c16c88e5bca72c4e166f89e8cf1a6dcce9c4d2cb8ec69d91bc51e7c8932f616b ===== */
/* 00443b20 stimer_get_expiry_ms */

#define k_stimer_expiry_off 0x18 /* expiry-in-ticks field offset */

int stimer_get_expiry_ms(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return g_stimer_tick_ms * *(int_u *)(timer + k_stimer_expiry_off);
}



/* ===== UNIT END 00443b20_stimer_get_expiry_ms ===== */
/* ===== UNIT BEGIN 00443b50_stimer_get_name BYTES=229 SHA256=a2d80f24889ca9a477ddd75c35d75b03ef27e4277ad13d5ac81bf0eade1cf0dc ===== */
/* 00443b50 stimer_get_name */

#define k_stimer_name_off 8 /* timer name pointer offset */

undefined4 stimer_get_name(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_name_off);
}



/* ===== UNIT END 00443b50_stimer_get_name ===== */
/* ===== UNIT BEGIN 00443b6c_stimer_get_id BYTES=219 SHA256=b98fff16529e0d5c6251615bb60ead7503ea4b1f6c1b2c722eb19afa1a437662 ===== */
/* 00443b6c stimer_get_id */

#define k_stimer_id_off 0xc /* timer id field offset */

undefined4 stimer_get_id(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_id_off);
}



/* ===== UNIT END 00443b6c_stimer_get_id ===== */
/* ===== UNIT BEGIN 00443b88_stimer_set_id BYTES=235 SHA256=4f3fa10c7146ed587faf3b4a1900d9016c9d95c7cb6fbd184ee708bb2993ae40 ===== */
/* 00443b88 stimer_set_id */

#define k_stimer_id_off 0xc /* timer id field offset */

void stimer_set_id(int timer,undefined4 timer_id)

{
  if (timer != 0) {
    *(undefined4 *)(timer + k_stimer_id_off) = timer_id;
  }
  return;
}



/* ===== UNIT END 00443b88_stimer_set_id ===== */
/* ===== UNIT BEGIN 00443b9c_stimer_is_active BYTES=198 SHA256=5473d3dc119214c93d56083ef499a23135712822cc4803fef15939744b8700c2 ===== */
/* 00443b9c stimer_is_active */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

undefined1 stimer_is_active(int timer)

{
  return *(undefined1 *)(timer + k_stimer_active_off);
}



/* ===== UNIT END 00443b9c_stimer_is_active ===== */
/* ===== UNIT BEGIN 00443ba8_stimer_reset BYTES=717 SHA256=0bf1e321121d68a8bda4fb82a7064c91a7a60ba90a8f8fb930047a3d209d8557 ===== */
/* 00443ba8 stimer_reset */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

void stimer_reset(undefined4 *timer)

{
  if (timer == (undefined4 *)0x0) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
  /* Reload the remaining ticks and re-link the timer if it was inactive. */
  timer[6] = timer[5];
  if (*(char *)((int)timer + k_stimer_active_off) == '\0') {
    *(undefined1 *)((int)timer + k_stimer_active_off) = 1;
    *(undefined4 **)(p_stimer_active_list + 4) = timer;
    *timer = p_stimer_active_list;
    timer[1] = &p_stimer_active_list;
    p_stimer_active_list = (undefined *)timer;
  }
  pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  return;
}



/* ===== UNIT END 00443ba8_stimer_reset ===== */
/* ===== UNIT BEGIN 00443c3c_stimer_start BYTES=750 SHA256=e3b186e76f378fda80f1f221f6fd814dc63e729a9186e41019aac156db85b475 ===== */
/* 00443c3c stimer_start */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

void stimer_start(undefined4 *timer)

{
  /* Link an inactive timer into the active list under g_stimer_mutex. */
  if ((timer == (undefined4 *)0x0) || (*(char *)((int)timer + k_stimer_active_off) != '\0')) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
  if (*(char *)((int)timer + k_stimer_active_off) == '\0') {
    *(undefined1 *)((int)timer + k_stimer_active_off) = 1;
    *(undefined4 **)(p_stimer_active_list + 4) = timer;
    *timer = p_stimer_active_list;
    timer[1] = &p_stimer_active_list;
    p_stimer_active_list = (undefined *)timer;
  }
  pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  return;
}



/* ===== UNIT END 00443c3c_stimer_start ===== */
/* ===== UNIT BEGIN 00443cd0_stimer_stop BYTES=723 SHA256=bc12f151df8ce12e39790c015c2456bf4f1838bf95c65ebedbbca6a8004edcdf ===== */
/* 00443cd0 stimer_stop */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

void stimer_stop(int_u *timer)

{
  int_u *p_prev;
  int next_node;
  
  /* Unlink an active timer from the list and clear its active flag. */
  if ((timer == (int_u *)0x0) || (*(char *)((int)timer + k_stimer_active_off) != '\x01')) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
  if (*(char *)((int)timer + k_stimer_active_off) == '\x01') {
    p_prev = (int_u *)timer[1];
    next_node = *timer;
    *(undefined1 *)((int)timer + k_stimer_active_off) = 0;
    *(int_u **)(next_node + 4) = p_prev;
    *p_prev = next_node;
  }
  pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  return;
}



/* ===== UNIT END 00443cd0_stimer_stop ===== */
/* ===== UNIT BEGIN 00443d5c_stimer_set_thread_period BYTES=258 SHA256=dcd3ad887c16ebd35d992f74941d871a896f9ac9b58517d34221621f68a437ab ===== */
/* 00443d5c stimer_set_thread_period */

#define k_usec_per_msec 1000 /* microseconds per millisecond */

void stimer_set_thread_period(int period_ms)

{
  g_stimer_tick_ms = period_ms;
  g_stimer_thread_sleep_us = period_ms * k_usec_per_msec;
  return;
}



/* ===== UNIT END 00443d5c_stimer_set_thread_period ===== */
/* ===== UNIT BEGIN 00443d7c_stimer_get_thread_period BYTES=117 SHA256=18e0641b7000ffc9722791d389aebe636f748114521709c5ac8945043f7cedf4 ===== */
/* 00443d7c stimer_get_thread_period */

undefined4 stimer_get_thread_period(void)

{
  return g_stimer_tick_ms;
}



/* ===== UNIT END 00443d7c_stimer_get_thread_period ===== */
