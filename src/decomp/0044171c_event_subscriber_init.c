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


