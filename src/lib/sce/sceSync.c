/* main/sceSync: Sony SDK (libfs) file system calls. */

extern int _sceCallCode(int arg, int code);

int sceUmount(int a) { return _sceCallCode(a, 0x15); }
