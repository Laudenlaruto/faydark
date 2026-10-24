/* main/kill_r: newlib's reentrant process calls (C library). */

int getpid(void);

int _getpid_r(void *ptr) { return getpid(); }
