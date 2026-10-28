/* main/pure_virtual: libgcc's __pure_virtual, C. */

extern void __terminate(void);

void __pure_virtual(void) { __terminate(); }
