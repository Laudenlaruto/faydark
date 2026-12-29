/* The DNAS2 library: small questions about its state, and the thread that aborts (0x1228B90 to 0x1229234). _sce_dnas2_symbol4 between them works on
   the scrambled functions and stays as it is. */
#include "dnas2_work.inc"

/* The number for the caller: the kind of error in the top byte, then three bytes the library was given. */
static inline int make_sub_code(int from)
{
    int code = (from << 24) | (work.f10684[2] << 2);

    return ((work.f10684[1] << 4 | work.f10684[0] << 8) & 0x3F0) | code;
}

/* Says what has happened: `event` and its result become the status that the caller of the library sees. -1 when it cannot come now. */
int _sce_dnas2_symbol15(int event, int result, int sub_code)
{
    sceDNAS2Status *status = &work.status;
    int r = 0;

    WaitSema(work.lock);
    switch (event) {
    case 0:
        if (result < 0) {
            status->code = 2;
            status->sub_code = 0;
        } else if (result == 10 || result == 11) {
            if (result == 10)
                status->code = 6;
            else if (result == 11)
                status->code = 7;
            status->sub_code = sub_code;
        } else {
            int from;

            switch (result) {
            case 4:
                status->code = 5;
                from = 1;
                break;
            case 8:
                status->code = 5;
                from = 2;
                break;
            case 7:
                status->code = 5;
                from = 3;
                break;
            case 13:
                status->code = 5;
                from = 4;
                break;
            default:
                r = -1;
                goto end;
            }
            status->sub_code = make_sub_code(from);
        }
        status->progress = 0;
        break;
    case 1:
        if (work.step != 0) {
            r = -1;
            goto end;
        }
        break;
    case 2:
        if (work.step != 1) {
            r = -1;
            goto end;
        }
        break;
    case 3:
        if (work.step != 2) {
            r = -1;
            goto end;
        }
        status->progress = work.step;
        break;
    case 4:
        if (work.step != 3) {
            r = -1;
            goto end;
        }
        break;
    case 5:
        switch (work.step) {
        case 4:
            status->progress = 3;
            break;
        case 7:
            status->code = 8;
            status->progress = work.step;
            status->sub_code = make_sub_code(3);
            break;
        default:
            r = -1;
            goto end;
        }
        break;
    case 7:
        if (work.step != 5) {
            r = -1;
            goto end;
        }
        status->progress = work.step;
        break;
    case 12:
        if (work.step != 4) {
            r = -1;
            goto end;
        }
        status->progress = 3;
        break;
    case 13:
        if (work.step != 12) {
            r = -1;
            goto end;
        }
        status->progress = 8;
        break;
    case 6:
        if (work.step != 4) {
            r = -1;
            goto end;
        }
        status->progress = 3;
        break;
    case 8:
        if (work.step != 6) {
            r = -1;
            goto end;
        }
        status->progress = 4;
        break;
    }
    work.step = event;
end:
    SignalSema(work.lock);
    return r;
}

int _sce_dnas2_symbol20(void) { return work.f106E4 > 0; }

int _sce_dnas2_symbol19(void) { return work.f106E8 > 0; }

int _sce_dnas2_symbol22(void)
{
    SignalSema(work.f106C0);
    return 0;
}

int _sce_dnas2_symbol12(void)
{
    SignalSema(work.f106C4);
    return 0;
}

int _sce_dnas2_symbol1(void) { return work.aborting > 0; }

/* The thread that aborts when it is woken. */
int _sce_dnas2_symbol17(void)
{
    if (sceNetGlueThreadInit(GetThreadId()) < 0)
        return 0;
    for (;;) {
        WaitSema(work.abort_sema);
        WaitSema(work.lock);
        work.f106F8 = 1;
        SignalSema(work.lock);
        sceDNAS2Abort();
    }
}
