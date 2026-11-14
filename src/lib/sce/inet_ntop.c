/* srs/sceInsockInetNtop: Sony SDK libinsck (ISC inet_ntop.c), errors through libinsck's errno. */

typedef unsigned int u_int;
typedef unsigned char u_char;
typedef unsigned int size_t;

extern int *__sceInsockErrnoLoc(void);
extern int sceInsockGetErrnoMode(void);
extern int *__errno(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern char *strcpy(char *d, const char *s);
extern size_t strlen(const char *s);
extern void *memset(void *d, int c, size_t n);

/* libinsck's errno, copied to the C library's when the errno mode says so */
#define SET_ERRNO(e)                                \
    {                                               \
        *__sceInsockErrnoLoc() = (e);               \
        if (sceInsockGetErrnoMode()) {              \
            int *p = __errno();                     \
                                                    \
            *p = *__sceInsockErrnoLoc();            \
        }                                           \
    }

static const char *inet_ntop4(const u_char *src, char *dst, size_t size);
static const char *inet_ntop6(const u_char *src, char *dst, size_t size);

const char *sceInsockInetNtop(int af, const void *src, char *dst, size_t size)
{
    switch (af) {
    case 2:
        return inet_ntop4(src, dst, size);
    case 28:
        return inet_ntop6(src, dst, size);
    }
    SET_ERRNO(106);
    return 0;
}

static const char *inet_ntop4(const u_char *src, char *dst, size_t size)
{
    static const char fmt[] = "%u.%u.%u.%u";
    char tmp[sizeof "255.255.255.255"];

    if (size < (size_t)sprintf(tmp, fmt, src[0], src[1], src[2], src[3])) {
        SET_ERRNO(28);
        return 0;
    }
    strcpy(dst, tmp);
    return dst;
}

static const char *inet_ntop6(const u_char *src, char *dst, size_t size)
{
    char tmp[sizeof "ffff:ffff:ffff:ffff:ffff:ffff:255.255.255.255"], *tp;
    struct {
        int base, len;
    } best, cur;
    u_int words[8];
    int i;

    memset(words, 0, sizeof words);
    for (i = 0; i < 16; i++)
        words[i / 2] |= src[i] << ((1 - (i % 2)) << 3);
    best.base = -1;
    cur.base = -1;
    for (i = 0; i < 8; i++) {
        if (words[i] == 0) {
            if (cur.base == -1) {
                cur.base = i;
                cur.len = 1;
            } else {
                cur.len++;
            }
        } else if (cur.base != -1) {
            if (best.base == -1 || cur.len > best.len)
                best = cur;
            cur.base = -1;
        }
    }
    if (cur.base != -1) {
        if (best.base == -1 || cur.len > best.len)
            best = cur;
    }
    if (best.base != -1 && best.len < 2)
        best.base = -1;
    tp = tmp;
    for (i = 0; i < 8; i++) {
        if (best.base != -1 && i >= best.base && i < best.base + best.len) {
            if (i == best.base)
                *tp++ = ':';
            continue;
        }
        if (i != 0)
            *tp++ = ':';
        if (i == 6 && best.base == 0 && (best.len == 6 || (best.len == 5 && words[5] == 0xffff))) {
            if (!inet_ntop4(src + 12, tp, sizeof tmp - (tp - tmp)))
                return 0;
            tp += strlen(tp);
            break;
        }
        tp += sprintf(tp, "%x", words[i]);
    }
    if (best.base != -1 && best.base + best.len == 8)
        *tp++ = ':';
    *tp++ = '\0';
    if ((size_t)(tp - tmp) > size) {
        SET_ERRNO(28);
        return 0;
    }
    strcpy(dst, tmp);
    return dst;
}
