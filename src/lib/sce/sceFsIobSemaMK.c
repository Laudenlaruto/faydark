/* main/sceFsIobSemaMK: Sony SDK (libfs) semaphore helpers. */

extern int _fs_semid[];         /* a static in the original (not gp-relative in retail) */

extern int SignalSema(int semid);

#ifdef NONMATCHING
/* retail is a bare `j SignalSema` with no frame (as for sceScfGetGMTfromRTC): ee-gcc -O2 wraps the tail call in an sp/ra save */
int _sceFsSigSema(void) { return SignalSema(_fs_semid[0]); }
#endif
