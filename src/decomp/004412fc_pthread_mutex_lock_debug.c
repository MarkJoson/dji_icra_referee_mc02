/* 004412fc pthread_mutex_lock_debug */

#define k_clock_monotonic 1 /* CLOCK_MONOTONIC */

int pthread_mutex_lock_debug(pthread_mutex_t *mutex)

{
  int try_rc;
  int lock_rc;
  undefined1 start_ts [12];
  
  /* Trylock, falling back to a blocking lock; timing is measured for diagnostics. */
  get_systemtime(k_clock_monotonic,start_ts);
  try_rc = pthread_mutex_trylock(mutex);
  lock_rc = 0;
  if (try_rc != 0) {
    lock_rc = pthread_mutex_lock(mutex);
  }
  get_timediff_us(k_clock_monotonic,start_ts);
  return lock_rc;
}


