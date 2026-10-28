/* main/GetRomName: Sony SDK (libscf) time helpers. */

extern void AdjustTime(void *time, int minutes);

#ifdef NONMATCHING
/* the console clock runs in JST: GMT is 9 hours earlier.
   retail is a bare `j AdjustTime` with no frame (probably assembly or another flag set);
   ee-gcc -O2 emits the sp/ra save around the tail call */
void sceScfGetGMTfromRTC(void *rtc) { AdjustTime(rtc, -9 * 60); }
#endif
