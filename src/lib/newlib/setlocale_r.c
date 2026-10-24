/* main/setlocale_r: newlib's locale functions (C library). */

extern char lconv[];  /* struct lconv, defined in this file in the original */

void *_localeconv_r(void *data) { return lconv; }
