// VIUSocketRecvThread: release the message pool.
extern void *sMessagePool;
extern "C" void __wrap_free(void *p);

#ifdef NONMATCHING
// matches with -G0 only.
void VIFreeUSocketExApi()
{
    __wrap_free(sMessagePool);
}
#endif
