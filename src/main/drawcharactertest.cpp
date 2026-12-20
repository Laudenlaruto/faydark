// drawCharacterTest (unit main/keyboardGetNextKey), on its own: a debug grid of the font's 256 characters.
void fontPrint(int x, int y, char *text, int color);
int sprintf(char *dst, const char *fmt, ...);

#ifdef NONMATCHING
// NONMATCHING: 48/75 aligned, size 0x12c vs 0x118 (retail shares one fontPrint call between the two label cases). A 17 by 17 grid: the hex digits label the row and column, and each cell
// shows the character at row * 16 + column.
void drawCharacterTest()
{
    int x = 0x50;
    for (int i = 0; i < 17; i++) {
        int y = 0x50;
        for (int j = 0; j < 17; j++) {
            if (i == 0) {
                if (j != 0) {
                    char buf[16];
                    sprintf(buf, "%x", j - 1);
                    fontPrint(x, y, buf, 100000);
                }
            } else if (j != 0) {
                char ch[2];
                ch[0] = (j - 1) * 16 + (i - 1);
                ch[1] = 0;
                fontPrint(x, y, ch, 100000);
            } else {
                char buf[16];
                sprintf(buf, "%x", i - 1);
                fontPrint(x, y, buf, 100000);
            }
            y += 0x14;
        }
        x += 0x14;
    }
}
#endif
