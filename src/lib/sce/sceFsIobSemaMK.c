/* main/sceFsIobSemaMK: Sony SDK (libfs) semaphore helpers. */

extern int _fs_semid[];         /* a static in the original (not gp-relative in retail) */

extern int SignalSema(int semid);

/* void: ee-gcc 2.9 turns a final void call into a bare `j` (it keeps the frame when the value is returned) */
void _sceFsSigSema(void) { SignalSema(_fs_semid[0]); }

extern int _sceCallCode(int arg, int code);

int sceRemove(int a) { return _sceCallCode(a, 6); }

int sceRmdir(int a) { return _sceCallCode(a, 8); }

int sceDelDrv(int a) { return _sceCallCode(a, 0x10); }

int sceChdir(int a) { return _sceCallCode(a, 0x12); }
