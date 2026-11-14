/* srs/sceInsockInetNtoa: Sony SDK libinsck (BSD inet_ntoa.c). */

typedef unsigned int u_int;

struct in_addr {
    u_int s_addr;
};

extern const char *sceInsockInetNtop(int af, const void *src, char *dst, u_int size);
extern char *strcpy(char *d, const char *s);

char *sceInsockInetNtoa(struct in_addr in)
{
    static char ret[18];

    strcpy(ret, "[inet_ntoa error]");
    sceInsockInetNtop(2, &in, ret, sizeof ret);
    return ret;
}
