/* main/user_strerror: newlib hook for user-defined error strings; none are defined. */

char *_user_strerror(int errnum, int internal, int *errptr) { return 0; }
