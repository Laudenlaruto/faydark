// Unit main/kputchar (the kernel's console output). Only drafts so far, nothing registered.

#ifdef NONMATCHING
extern "C" void kputchar_void(int c) __asm__("kputchar");

// 10/15 aligned, size 0x3c vs 0x34: retail makes the final kputchar(c) an ordinary call (jal, nop, jr) and schedules `li a0,10` before
// the `ld ra` of the tail call; ours turns both calls into tail calls.
// Sends a character to the console, a newline as CR LF.
extern "C" void serialPutchar(int c)
{
    if (c == 10) {
        kputchar_void(13);
        kputchar_void(10);
        return;
    }
    kputchar_void(c);
}

// kputchar (0x2D6778) is not drafted: retail spins on the volatile word at 0x1000F130 (& 0x8000) with three nops between the
// andi and the branch (probably the R5900 short-loop workaround), then stores the byte at 0x1000F180 and returns it.
#endif
