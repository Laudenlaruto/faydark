/* Stand-in for Sony's thread header for libgcc (GCC picks it up as gthr-default.h with -DHAVE_GTHR_DEFAULT;
   the original is not public). Written from what the retail code does:
   - every mutex is one EE kernel semaphore, whose id is in the SDK's __sce_eh_sema_id: frame-dwarf2.c's
     __register_frame_info does WaitSema(__sce_eh_sema_id), SignalSema(__sce_eh_sema_id), not reading its
     object_mutex, with no "threads active" test and no once-initialisation;
   - thread-specific data is one table indexed by GetThreadId(), whatever the key (libgcc2.c's
     eh_context_specific reads key_value[GetThreadId()] and frees the old value before storing a new one);
   - __gthread_once does nothing and reports success (eh_context_initialize never calls
     eh_threads_initialize, and tests only the function pointer). */
#ifndef __gthr_ee_h
#define __gthr_ee_h
#define __GTHREADS 1

typedef int __gthread_key_t;
typedef int __gthread_once_t;
typedef int __gthread_mutex_t;

#define __GTHREAD_ONCE_INIT 0
#define __GTHREAD_MUTEX_INIT 0

extern int GetThreadId (void);
extern int WaitSema (int);
extern int SignalSema (int);
extern int PollSema (int);
extern void free (void *);
extern int __sce_eh_sema_id;

static void *key_value[256];

static inline int
__gthread_active_p (void)
{
  return 1;
}

static inline int
__gthread_once (__gthread_once_t *once, void (*func) (void))
{
  return 0;
}

static inline int
__gthread_key_create (__gthread_key_t *key, void (*dtor) (void *))
{
  return 0;
}

static inline int
__gthread_key_dtor (__gthread_key_t key, void *ptr)
{
  return 0;
}

static inline int
__gthread_key_delete (__gthread_key_t key)
{
  return 0;
}

static inline void *
__gthread_getspecific (__gthread_key_t key)
{
  return key_value[GetThreadId ()];
}

static inline int
__gthread_setspecific (__gthread_key_t key, const void *ptr)
{
  void *old = key_value[GetThreadId ()];
  if (old)
    free (old);
  key_value[GetThreadId ()] = (void *) ptr;
  return 0;
}

static inline int
__gthread_mutex_lock (__gthread_mutex_t *mutex)
{
  WaitSema (__sce_eh_sema_id);
  return 0;
}

static inline int
__gthread_mutex_trylock (__gthread_mutex_t *mutex)
{
  return PollSema (__sce_eh_sema_id);
}

static inline int
__gthread_mutex_unlock (__gthread_mutex_t *mutex)
{
  SignalSema (__sce_eh_sema_id);
  return 0;
}

#endif
