/* main/DIntr: Sony SDK libkernl, interrupt enable and disable. */

#ifdef NONMATCHING
/* NONMATCHING: hand-written (mfc0, di, sync.p loop); no C form. */
int DIntr(void) {
    return 0;
}
#endif

#ifdef NONMATCHING
/* NONMATCHING: hand-written (mfc0, ei); no C form. */
int EIntr(void) {
    return 0;
}
#endif
