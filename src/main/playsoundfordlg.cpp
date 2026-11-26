// Unit main/playSoundForDlg: dialog state accessors.
extern void *curDlg;
extern void *dialogCreature;

void *DLG_GetDialogCreature()
{
    if (curDlg != 0) {
        return dialogCreature;
    }
    return 0;
}

struct DlgAnim {                // the two animations of the dialog box (0x10 bytes each)
    void *data;                 // 0x00: allocated while the animation is loaded
    char pad04[0x0C];
};

extern DlgAnim anim_007D0DC8[2];
extern int realDlgPos;
extern char *dialogLumpName;
extern int dialogMutex;
extern int activePlayer;
extern int dlgPos;
extern int optionsShowing;
extern int swooping;
extern int DLG_SwoopMode;
void memFree(void *p);

#ifdef NONMATCHING
// Draft, 31/32 aligned, same size: only the order of the stores differs (retail writes dlgPos after activePlayer, ours hoists
// it next to realDlgPos whichever way the statements are ordered).
// Frees the two dialog animations and resets the state of the dialog system (no dialog, nobody talking).
void DLG_Clear(void)
{
    for (int i = 0; i < 2; i++) {
        if (anim_007D0DC8[i].data) {
            memFree(anim_007D0DC8[i].data);
            anim_007D0DC8[i].data = 0;
        }
    }
    dialogCreature = 0;
    realDlgPos = -1;
    dialogLumpName = 0;
    dialogMutex = 0;
    curDlg = 0;
    activePlayer = 0;
    dlgPos = -1;
    optionsShowing = 0;
    swooping = 0;
    DLG_SwoopMode = 0;
}
#endif

extern void *boxTex;
extern const char D_0046CDD8[];         // "dlgbox.lmp"
extern const char D_00485048[];         // "box.tex"
extern const char D_0046CDE8[];         // "Dialog Demon Run"
extern const char D_0046CE00[];         // "Dialog Demon Draw"
void *lumpFindResource(char *lump, char *name);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void runDialog(void);
void drawDialog(void);

// Starts the dialog system: loads the box texture and adds the dialog run and draw tasks.
void DLG_Init(void)
{
    boxTex = lumpFindResource((char *)D_0046CDD8, (char *)D_00485048);
    engineAddTask(runDialog, 0x6E, (char *)D_0046CDE8, 0);
    engineAddTask(drawDialog, 0x6E, (char *)D_0046CE00, 1);
    curDlg = 0;
}
