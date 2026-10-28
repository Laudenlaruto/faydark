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
