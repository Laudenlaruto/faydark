/* main/malloc_lock: Sony's malloc lock for the EE's newlib (their libc/stdlib/mlock.c; not public): a recursive
   lock on one kernel semaphore of the SDK, owned by a thread id. */

struct _reent;

int GetThreadId(void);
int WaitSema(int);
int SignalSema(int);

extern int __sce_sema_id;
extern int __malloc_lock_owner;   /* -1 when free */
extern int call_count;            /* a static of this file in the original */

void __malloc_lock(struct _reent *ptr) {
    int id = GetThreadId();

    if (__malloc_lock_owner == id) {
        call_count++;
    } else {
        WaitSema(__sce_sema_id);
        __malloc_lock_owner = id;
        call_count++;
    }
}

void __malloc_unlock(struct _reent *ptr) {
    if (--call_count == 0) {
        __malloc_lock_owner = -1;
        SignalSema(__sce_sema_id);
    }
}
