/* main/CallRpc: Sony SDK (libnet) RPC helpers. */

extern int WaitInterface(int a, int b, int c, int d, int what);

int WaitInterfaceAttached(int a, int b, int c, int d) { return WaitInterface(a, b, c, d, 33); }

int WaitInterfaceStarted(int a, int b, int c, int d) { return WaitInterface(a, b, c, d, 34); }
