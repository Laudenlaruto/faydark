/* main/kputchar: Sony SDK kernel console output. */
typedef char *va_list;
/* EABI: the unnamed arguments start in the register save area below the caller's. */
#define va_start(ap, last) \
    ((ap) = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : 8 - __builtin_args_info(2)) * 8)

/* The EE serial port's status and transmit registers. */
#define SIO_ISR (*(volatile unsigned int *)0x1000F130)
#define SIO_TXFIFO (*(volatile unsigned char *)0x1000F180)

extern int count;
extern char linebuf[];
extern void (*_putchar)(int c);
extern int kputs(const char *s);
extern int kputchar(int c);
extern void _printf(const char *fmt, va_list args);

#ifdef NONMATCHING
/* Not matching: retail leaves the return's delay slot empty after the store. */
int kputchar(int c)
{
    while (SIO_ISR & 0x8000)
        ;
    SIO_TXFIFO = c;
    return c;
}
#endif

void deci2Putchar(int c)
{
    if (count >= 0x7E) {
        count = 0;
        linebuf[0x7F] = 0;
        kputs(linebuf);
    }
    if (c == '\n') {
        int n = count;

        count = 0;
        linebuf[n] = c;
        linebuf[n + 1] = 0;
        kputs(linebuf);
    } else {
        linebuf[count++] = c;
    }
}

void serialPutchar(int c)
{
    if (c == '\n') {
        kputchar('\r');
        kputchar('\n');
    } else {
        kputchar(c);
    }
}

void kprintf(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    _printf(fmt, args);
}

void scePrintf(const char *fmt, ...)
{
    va_list args;
    void (*old)(int c) = _putchar;

    _putchar = deci2Putchar;
    va_start(args, fmt);
    _printf(fmt, args);
    _putchar = old;
}
