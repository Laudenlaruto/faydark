// Unit main/cacheClear: texture cache helpers.
void textureSmoothBorder(int, int, int, int, int, unsigned int, int, int, int);

void textureDrawBorder(int x, int y, int w, int h, int color, unsigned int flags, char *unused, int a, int b)
{
    textureSmoothBorder(x - 1, y - 4, w + 2, h + 8, color, flags, 2, a, b);
}

unsigned int *skipHuffman(unsigned int *p)
{
    p++;
    while (p[1] != -1) {
        p += 2;
    }
    return p + 2;
}
