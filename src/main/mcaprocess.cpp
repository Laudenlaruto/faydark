// Unit main/MCA_Process.

extern int MCA_Formatted[2][4];     // per memory card slot and port: formatted, -1 until known
extern int MCA_Present[2][4];       // per memory card slot and port: card present

extern int checkResults;
extern "C" int sceMcSync(int mode, int *cmd, int *result);
int commandQueueEmpty();

// Whether a memory card command is still going: results are being checked, the card library is busy, or commands are queued.
int MCA_Busy()
{
    if (checkResults == 1)
        return 1;
    if (sceMcSync(1, 0, 0) == 0)
        return 1;
    return commandQueueEmpty() == 0;
}

// Forgets everything known about the cards.
void MCA_ClearInfo()
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 4; j++) {
            MCA_Present[i][j] = 0;
            MCA_Formatted[i][j] = -1;
        }
    }
}
