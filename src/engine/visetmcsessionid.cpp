// Memory card session id.

extern "C" void scePrintf(const char *fmt, ...);

extern unsigned long sSessionId;

#ifdef NONMATCHING
// matches only with -G0 (retail engine uses no gp-relative access)
void VISetMcSessionId(unsigned long id)
{
    scePrintf("VISetMcSessionId()\n");
    sSessionId = id;
}
#endif
