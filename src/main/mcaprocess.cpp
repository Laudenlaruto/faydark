// Unit main/MCA_Process.

extern int MCA_Formatted[2][4];     // per memory card slot and port: formatted, -1 until known
extern int MCA_Present[2][4];       // per memory card slot and port: card present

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
