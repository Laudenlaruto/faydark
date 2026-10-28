/* main/supplement_crt0: Sony SDK startup support. */

extern int __sce_eh_sema_id[];  /* not gp-relative in retail */

int __sceKernlGetEhSemaId(void) { return __sce_eh_sema_id[0]; }
