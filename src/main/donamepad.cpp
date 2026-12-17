// doNamePad (unit main/playerSelectionStart): one frame of the name entry grid: moves the cursor over the letter grid and the two
// special cells (-2 space, -1 done), switches case, deletes and accepts. Returns -1 to go back, 1 when the name is done.
struct PadRec {
    int pad[22];
};

extern PadRec pad[];
extern int curPlayer;
extern int nameGridCount;
extern int nameGridPos;
extern int nameGridW;
extern int namePos;
extern float otherHermiteTime;
extern int padAcceptButton;
extern int padAcceptButtonFontChar;
extern int padBackButton;
extern unsigned char fontGrid[];
extern signed char playerSelectInfo[];
extern signed char showNoNamePrompt;
extern char D_00485F68[];
extern char D_004763F8[];
extern char D_00476258[];
extern char D_00476270[];
extern char D_00476410[];
extern char D_00476868[];
extern char D_00476878[];
extern unsigned short hudFooterUni[];

extern "C" unsigned int strlen(const char *);
struct AnimationHeader;
class GameObject;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float v);
void *lumpFindResource(char *lump, char *name);
unsigned short *textGetString(char *name);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
void hudShowMsg(unsigned short *title, unsigned short *a, unsigned short *b, int x, int y, int z);
void setNewGridPosition(int pos, int snap);

#ifdef NONMATCHING
// NONMATCHING draft, 329/453 aligned (0x708 vs 0x714; the branch layout of the four direction cases and the shared return differ): written from the m2c output and the asm (up, left, right and down move the cursor
// with wrap-around between the grid and the two special cells, the shoulder button flips the case of the letters, 0x80 deletes).
int doNamePad(void)
{
    if (otherHermiteTime == 1.0f) {
        int snap = 0;
        int pos;
        int buttons;
        int c;

        if (showNoNamePrompt != 0) {
            usprintf(hudFooterUni, textGetString(D_00476410), (float)padAcceptButtonFontChar, 0, 0, 0, 0, 0, 0, 0);
            hudShowMsg(textGetString(D_00476868), textGetString(D_00476878), hudFooterUni, 0x80, 0, 0);
            if (pad[curPlayer].pad[3] & padAcceptButton)
                showNoNamePrompt = 0;
            return 0;
        }
        pos = (nameGridPos != -3) ? nameGridPos : 0;
        buttons = pad[curPlayer].pad[4];
        if (buttons & 0x101000) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485F68, D_004763F8), 0, 1.0f);
            if (pos < 0) {
                if (pos == -2)
                    pos = nameGridCount - nameGridW + 1;
                else if (pos == -1)
                    pos = nameGridCount - nameGridW + 5;
            } else if (pos - nameGridW < 0) {
                int m = pos % nameGridW;
                snap = 1;
                if (m < 8) {
                    pos += nameGridW * 6;
                    if (m >= 4)
                        pos = -2;
                } else {
                    pos = -1;
                }
            } else {
                pos -= nameGridW;
            }
        } else if (buttons & 0x408000) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485F68, D_004763F8), 0, 1.0f);
            if (pos != -2) {
                if (pos % nameGridW != 0) {
                    pos--;
                } else {
                    snap = 1;
                    pos = (nameGridPos / nameGridW != 6) ? pos + nameGridW - 1 : -1;
                }
            } else {
                snap = 1;
                pos = nameGridCount - 1;
            }
        } else if (buttons & 0x802000) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485F68, D_004763F8), 0, 1.0f);
            if (pos != -1) {
                if (pos % nameGridW == nameGridW - 1) {
                    snap = 1;
                    pos = pos - nameGridW + 1;
                } else if (pos + 1 >= nameGridCount) {
                    pos = -2;
                    snap = 1;
                } else {
                    pos++;
                }
            } else {
                snap = 1;
                pos = nameGridCount - nameGridCount % nameGridW;
            }
        } else if (buttons & 0x204000) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485F68, D_004763F8), 0, 1.0f);
            if (pos >= 0) {
                if (pos + nameGridW >= nameGridCount) {
                    int m = pos % nameGridW;
                    if (m >= 8) {
                        pos = -1;
                    } else if (m >= 4) {
                        pos = -2;
                    } else {
                        snap = 1;
                        pos -= nameGridW * 6;
                    }
                } else {
                    pos += nameGridW;
                }
            } else {
                snap = 1;
                pos = (pos == -1) ? nameGridW - 1 : nameGridW - 5;
            }
        }
        setNewGridPosition(pos, snap);
        c = curPlayer;
        if (pad[c].pad[2] & 8) {
            if (fontGrid[0] != 0x41) {
                int k;
                for (k = 0; k < 0x1A; k++)
                    fontGrid[k] += 0xE0;
            }
        } else if (fontGrid[0] != 0x61) {
            int k;
            for (k = 0; k < 0x1A; k++)
                fontGrid[k] += 0x20;
        }
        if ((pad[c].pad[4] & 0x80) && namePos != 0) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485F68, D_00476270), 0, 1.0f);
            namePos--;
            playerSelectInfo[curPlayer * 0x29 + namePos] = 0;
        }
        buttons = pad[c].pad[3];
        if (buttons & padBackButton)
            return -1;
        if (buttons & padAcceptButton) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485F68, D_00476258), 0, 1.0f);
            if (nameGridPos == -2) {
                if (namePos < 0x1E) {
                    playerSelectInfo[curPlayer * 0x29 + namePos] = 0x20;
                    namePos++;
                }
                return 0;
            }
            if (nameGridPos == -1) {
                int i = 0;
                while (i < (int)strlen((char *)playerSelectInfo + curPlayer * 0x29)) {
                    if (playerSelectInfo[curPlayer * 0x29 + i] != 0x20)
                        break;
                    i++;
                }
                if (i != (int)strlen((char *)playerSelectInfo + curPlayer * 0x29))
                    return 1;
                showNoNamePrompt = 1;
                return 0;
            }
            if (namePos < 0x1E) {
                playerSelectInfo[curPlayer * 0x29 + namePos] = fontGrid[nameGridPos];
                namePos++;
            }
        }
        return 0;
    }
    {
        float t = otherHermiteTime + 0.25f;
        if (t > 1.0f)
            otherHermiteTime = 1.0f;
        else
            otherHermiteTime = t;
    }
    return 0;
}
#endif
