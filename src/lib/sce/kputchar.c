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
extern void kprintf(const char *fmt, ...);
extern int DIntr(void);
extern int EIntr(void);

int kputchar(int c)
{
    while (SIO_ISR & 0x8000)
        ;
    SIO_TXFIFO = c;
    return c;
}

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

#define va_arg(ap, type) (*(type *)(((ap) += 8) - 8))

/* The integer nearest to the double that has the bits x. */
int ftoi(unsigned long x)
{
    unsigned long m = x;
    long e = (m << 1) >> 53;

    e -= 1075;
    if (e < -53)
        return 0;
    if (e >= 13)
        return 9999;
    m = m << 12 >> 12;
    m |= 1L << 52;
    if (e < 0) {
        e = -e;
        m >>= (int)(e - 2);
        if ((m & 3) == 3)
            m = (m >> 2) + 1;
        else
            m >>= 2;
    } else {
        m <<= (int)e;
    }
    return m;
}

/* Prints x as 0.dddddde+n. */
void printfloat(double x)
{
    int e = 0;
    int n;

    if (x < 0) {
        x = 0 - x;
        _putchar('-');
    }
    if (x < 0.1) {
        while (x < 0.1) {
            x *= 10;
            e--;
        }
    } else if (x >= 1) {
        while (x >= 1) {
            x /= 10;
            e++;
        }
    }
    n = ftoi((unsigned long)(x * 1000000));
    kprintf("0.%d", n);
    if (e >= 0)
        kprintf("e+%d", e);
    else
        kprintf("e%d", e);
}

void _printf(const char *fmt, va_list ap)
{
    char buf[32];
    int oi;
    char *p;
    char *end;
    char *pad;              /* where a zero-padded number starts */
    char *s;
    int size;
    int n;
    int next;
    unsigned long v;
    unsigned long digit;
    long sv;
    float f;

    oi = DIntr();
    for (; *fmt; fmt++) {
        pad = 0;
        size = 0;
        if (*fmt == '%') {
        next_char:
            fmt++;
            switch (*fmt) {
            case '0':
                n = fmt[1] - '0';
                next = fmt[2];
                if ((unsigned char)n >= 10)
                    goto next_char;
                if ((unsigned int)(next - '0') < 10) {
                    n = n * 10 + (next - '0');
                    fmt += 2;
                    if (n >= 32)
                        n = 31;
                } else {
                    fmt++;
                }
                end = &buf[31];
                pad = end - n;
                for (; n > 0; n--)
                    buf[31 - n] = '0';
                goto next_char;
            case 'l':
                size = 'l';
                goto next_char;
            case 'h':
                size = 'h';
                goto next_char;
            case 'o':
                if (size == 'l')
                    v = va_arg(ap, unsigned long);
                else if (size == 'h')
                    v = va_arg(ap, unsigned short);
                else
                    v = va_arg(ap, unsigned int);
                p = buf + 31;
                *p = 0;
                if (v == 0)
                    *--p = '0';
                else
                    for (; v; v >>= 3)
                        *--p = (v & 7) + '0';
                if (pad && pad < p)
                    p = pad;
                while (*p)
                    _putchar(*p++);
                break;
            case 'x':
                if (size == 'l')
                    v = va_arg(ap, unsigned long);
                else if (size == 'h')
                    v = va_arg(ap, unsigned short);
                else
                    v = va_arg(ap, unsigned int);
                p = buf + 31;
                *p = 0;
                if (v == 0) {
                    *--p = '0';
                } else {
                    for (; v; v >>= 4) {
                        digit = v & 15;
                        if (digit < 10)
                            *--p = digit + '0';
                        else
                            *--p = digit + 'a' - 10;
                    }
                }
                if (pad && pad < p)
                    p = pad;
                while (*p)
                    _putchar(*p++);
                break;
            case 'd':
                if (size == 'l')
                    sv = va_arg(ap, long);
                else if (size == 'h')
                    sv = va_arg(ap, short);
                else
                    sv = va_arg(ap, int);
                p = buf + 31;
                *p = 0;
                if (sv == 0) {
                    *--p = '0';
                } else {
                    if (sv < 0) {
                        sv = -sv;
                        _putchar('-');
                    }
                    for (; sv; sv /= 10)
                        *--p = sv % 10 + '0';
                }
                if (pad && pad < p)
                    p = pad;
                while (*p)
                    _putchar(*p++);
                break;
            case 'u':
                if (size == 'l')
                    v = va_arg(ap, unsigned long);
                else if (size == 'h')
                    v = va_arg(ap, unsigned short);
                else
                    v = va_arg(ap, unsigned int);
                p = buf + 31;
                *p = 0;
                if (v == 0)
                    *--p = '0';
                else
                    for (; v; v /= 10)
                        *--p = v % 10 + '0';
                if (pad && pad < p)
                    p = pad;
                while (*p)
                    _putchar(*p++);
                break;
            case 'e':
            case 'f':
                f = va_arg(ap, double);
                if (f == 0)
                    _putchar('0');
                else
                    printfloat(f);
                break;
            case 's':
                s = va_arg(ap, char *);
                if (*s == 0) {
                    _putchar('(');
                    _putchar('n');
                    _putchar('u');
                    _putchar('l');
                    _putchar('l');
                    _putchar(')');
                } else {
                    for (p = s; *p; p++)
                        _putchar(*p);
                }
                break;
            case 'c':
                sv = va_arg(ap, char);
                _putchar(sv);
                break;
            }
        } else {
            _putchar(*fmt);
        }
    }
    if (oi)
        EIntr();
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
