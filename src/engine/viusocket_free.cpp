// VIUSocketRecvThread: release the message pool.
extern void *sMessagePool;
extern "C" void __wrap_free(void *p);

void VIFreeUSocketExApi()
{
    __wrap_free(sMessagePool);
}
