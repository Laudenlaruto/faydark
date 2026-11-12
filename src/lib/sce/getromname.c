/* main/GetRomName: Sony SDK (libscf) time helpers. */

extern void AdjustTime(void *time, int minutes);

/* the console clock runs in JST: GMT is 9 hours earlier */
void sceScfGetGMTfromRTC(void *rtc) { AdjustTime(rtc, -9 * 60); }
