/* srs/strtoui_internal .. srs/sceInsockInetNetwork: Sony SDK libinsck, address parsing (BSD inet_addr.c). */

typedef unsigned int u_int;
typedef unsigned char u_char;

struct in_addr {
    u_int s_addr;
};

extern u_int sceInsockHtonl(u_int x);

#define ISSPACE(c) ((u_int)((c) - 9) < 5 || (c) == ' ')
#define ISDIGIT(c) ((u_char)((c) - '0') < 10)
#define ISUPPER(c) ((u_char)((c) - 'A') < 26)
#define ISLOWER(c) ((u_char)((c) - 'a') < 26)

static u_int strtoui_internal(const char *nptr, char **endptr, int base, int *err)
{
    const char *s = nptr;
    u_int acc, cutoff;
    u_char c;
    int neg = 0, any, cutlim;

    do {
        c = *s++;
    } while (ISSPACE(c));
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;
    cutoff = 0xffffffffU / (u_int)base;
    cutlim = 0xffffffffU % (u_int)base;
    for (acc = 0, any = 0;; c = *s++) {
        if ((signed char)c < 0)
            break;
        if (ISDIGIT(c))
            c -= '0';
        else if (ISUPPER(c) || ISLOWER(c))
            c -= ISUPPER(c) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (c >= base)
            break;
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim)) {
            any = -1;
        } else {
            any = 1;
            acc *= base;
            acc += c;
        }
    }
    if (any < 0) {
        acc = 0xffffffff;
        *err = 34;
    } else if (neg) {
        acc = -acc;
    }
    if (endptr != 0)
        *endptr = (char *)(any ? s - 1 : nptr);
    return acc;
}

int sceInsockInetAton(const char *cp, struct in_addr *addr);

u_int sceInsockInetAddr(const char *cp)
{
    struct in_addr val;

    if (sceInsockInetAton(cp, &val))
        return val.s_addr;
    return 0xffffffff;
}

#ifdef NONMATCHING
/* 117 of 130 aligned: retail keeps n and the parts pointer in each other's registers, and loads the
 * character once for the switch and once for isspace. */
int sceInsockInetAton(const char *cp, struct in_addr *addr)
{
    int gotend, n, err;
    u_int parts[4], *pp;
    u_int val;
    char *c, *endptr;

    c = (char *)cp;
    gotend = 0;
    n = 0;
    pp = parts;
    while (!gotend) {
        err = 0;
        val = strtoui_internal(c, &endptr, 0, &err);
        if (err == 34)
            return 0;
        if (endptr == c)
            return 0;
        *pp = val;
        c = endptr;
        switch (*c) {
        case '.':
            if (n == 3)
                return 0;
            n++;
            c++;
            pp++;
            break;
        case '\0':
            gotend = 1;
            break;
        default:
            if (ISSPACE((u_char)*c)) {
                gotend = 1;
                break;
            }
            return 0;
        }
    }
    switch (n) {
    case 0:
        break;
    case 1:
        if (val > 0xffffff || parts[0] > 0xff)
            return 0;
        val |= parts[0] << 24;
        break;
    case 2:
        if (val > 0xffff || parts[0] > 0xff || parts[1] > 0xff)
            return 0;
        val |= (parts[0] << 24) | (parts[1] << 16);
        break;
    case 3:
        if (val > 0xff || parts[0] > 0xff || parts[1] > 0xff || parts[2] > 0xff)
            return 0;
        val |= (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8);
        break;
    }
    if (addr)
        addr->s_addr = sceInsockHtonl(val);
    return 1;
}
#endif

u_int sceInsockInetLnaof(struct in_addr in)
{
    u_int i = sceInsockHtonl(in.s_addr);

    if ((i & 0x80000000) == 0)
        return i & 0xffffff;
    if ((i & 0xc0000000) == 0x80000000)
        return i & 0xffff;
    return i & 0xff;
}

struct in_addr sceInsockInetMakeaddr(u_int net, u_int host)
{
    struct in_addr a;
    u_int addr;

    if (net < 128)
        addr = (net << 24) | (host & 0xffffff);
    else if (net < 65536)
        addr = (net << 16) | (host & 0xffff);
    else if (net < 16777216)
        addr = (net << 8) | (host & 0xff);
    else
        addr = net | host;
    a.s_addr = sceInsockHtonl(addr);
    return a;
}

u_int sceInsockInetNetof(struct in_addr in)
{
    u_int i = sceInsockHtonl(in.s_addr);

    if ((i & 0x80000000) == 0)
        return (i & 0xff000000) >> 24;
    if ((i & 0xc0000000) == 0x80000000)
        return (i & 0xffff0000) >> 16;
    return (i & 0xffffff00) >> 8;
}

#ifdef NONMATCHING
/* 75 of 111 aligned: retail's hex-digit test reads a register that is never set in the function (a
 * loop-invariant isdigit of it is hoisted), so Sony's ctype macro here is not plain C; not reproduced. */
u_int sceInsockInetNetwork(const char *cp)
{
    u_int val, base, n, i;
    char c;
    u_int parts[4], *pp = parts;

again:
    val = 0;
    base = 10;
    if (*cp == '0') {
        base = 8;
        cp++;
    }
    if (*cp == 'x' || *cp == 'X') {
        base = 16;
        cp++;
    }
    while ((c = *cp) != 0) {
        if (ISDIGIT((u_char)c)) {
            val = val * base + (c - '0');
            cp++;
            continue;
        }
        if (base == 16 && (ISDIGIT((u_char)c) || (u_char)((u_char)c - 'a') < 6 || (u_char)((u_char)c - 'A') < 6)) {
            val = (val << 4) + (c + 10 - (ISLOWER((u_char)c) ? 'a' : 'A'));
            cp++;
            continue;
        }
        break;
    }
    if (*cp == '.') {
        if (pp >= parts + 3)
            return 0xffffffff;
        *pp++ = val;
        cp++;
        goto again;
    }
    if (*cp && !ISSPACE((u_char)*cp))
        return 0xffffffff;
    *pp++ = val;
    n = pp - parts;
    for (val = 0, i = 0; i < n; i++) {
        val <<= 8;
        val |= parts[i] & 0xff;
    }
    return val;
}
#endif
