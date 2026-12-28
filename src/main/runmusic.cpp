// runMusic (unit main/runMusic).
#include "sound.h"

extern "C" int strcmp(const char *a, const char *b);
extern "C" char *strstr(const char *s, const char *what);
extern "C" void *memset(void *p, int value, unsigned int size);

DialogDirEntry *soundGetDialogDir();
void *soundGetGlobalDialogDir();
int soundAllFlags(int stream);
void soundStartMusic(char *name, int flags);
void soundStartGlobalMusic(char *name, int flags);
void soundStartDialogStream(int stream, int index, int volume);

extern unsigned int eRandState;
extern signed char cutMode;
extern char levelName[];
extern int frameNm;
extern int drawFrameNm;
extern int musicTimer asm("musicTimer_004866C4");   // static in the unit
extern char worldActivityLevel[32];     // how much happened in each of the last 32 half seconds, a ring
extern short startScorePos;             // its oldest entry
extern short currScorePos;              // its newest entry
extern float currActivityScore;
extern int lastMusicState;              // -1 = ambience, 0 = the level's theme, 1 = music of the surroundings, 2 = battle
extern int timeLastTransition;
extern short numEnvironments;

extern char D_004866D8[];       // "kelsel"
extern char D_004866E0[];       // "kelsel2"
extern char D_004866E8[];       // "_env_"
extern char D_004866F0[];       // "amb_"
extern char D_004866F8[];       // "mx_env"
extern char D_0047ACB0[];       // "mx_theme"
extern char D_0047ACC0[];       // "mx_boss_g"

inline unsigned int randomNumber()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return eRandState >> 16;
}

#define MUSIC_PLAYS ((soundAllFlags(0) & 0x20) || (soundAllFlags(0) & 0x40) || (soundAllFlags(0) & 0x80) || (soundAllFlags(0) & 0x100))

inline void enterMusicState(int state)
{
    lastMusicState = state;
    timeLastTransition = frameNm;
}

inline void startTheme()
{
    DialogDirEntry *dir = soundGetDialogDir();
    if (dir) {
        int i;
        for (i = 0; dir[i].name[0]; i++)
            if (strstr(dir[i].name, D_0047ACB0))
                break;
        if (dir[i].name[0]) {
            soundStartMusic(dir[i].name, 0x202);
            enterMusicState(0);
        }
    }
}

inline void startSurroundings()
{
    DialogDirEntry *dir = soundGetDialogDir();
    if (dir) {
        int n = (int)randomNumber() % numEnvironments + 1;
        int found = 0;
        int i;
        for (i = 0; dir[i].name[0]; i++) {
            if (strstr(dir[i].name, D_004866F8))
                found++;
            if (found == n)
                break;
        }
        if (dir[i].name[0]) {
            soundStartMusic(dir[i].name, 0x202);
            enterMusicState(1);
        }
    }
}

inline void startBattle()
{
    DialogDirEntry *dir = (DialogDirEntry *)soundGetGlobalDialogDir();
    if (dir) {
        int n = randomNumber() % 4 + 1;
        int found = 0;
        int i;
        for (i = 0; dir[i].name[0]; i++) {
            if (strstr(dir[i].name, D_0047ACC0))
                found++;
            if (found == n)
                break;
        }
        if (dir[i].name[0]) {
            soundStartGlobalMusic(dir[i].name, 0x203);
            enterMusicState(2);
        }
    }
}

inline void startAmbience()
{
    DialogDirEntry *dir = soundGetDialogDir();
    if (dir) {
        int i;
        for (i = 0; dir[i].name[0]; i++)
            if (strstr(dir[i].name, D_004866F0))
                break;
        if (dir[i].name[0]) {
            soundStartDialogStream(0, i, 0x203);
            enterMusicState(-1);
        }
    }
}

// Picks the music, twice a second: how much happened lately decides between ambience, the level's theme or the music of its
// surroundings, and battle music. On the two "kelsel" levels and in cut scenes only the surroundings' music plays, every four to
// six minutes, over the ambience.
void runMusic()
{
    memset(worldActivityLevel, 0, sizeof(worldActivityLevel));
    if (cutMode || strcmp(levelName + 0x51, D_004866D8) == 0 || strcmp(levelName + 0x51, D_004866E0) == 0) {
        if (--musicTimer <= 0) {
            musicTimer = randomNumber() % 7200 + 14400;
            if (!(soundAllFlags(0) & 0x20)) {
                DialogDirEntry *dir = soundGetDialogDir();
                if (dir) {
                    int i;
                    for (i = 0; dir[i].name[0]; i++) {
                        if (strstr(dir[i].name, D_004866E8))
                            break;
                        if (strstr(dir[i].name, D_0047ACB0))
                            break;
                    }
                    if (dir[i].name[0])
                        soundStartMusic(dir[i].name, 2);
                }
            }
        }
        if ((drawFrameNm & 0xF) == 0 && soundGetStreamPlayStatus(0) == 0) {
            DialogDirEntry *dir = soundGetDialogDir();
            if (dir) {
                int i;
                for (i = 0; dir[i].name[0]; i++)
                    if (strstr(dir[i].name, D_004866F0))
                        break;
                if (dir[i].name[0])
                    soundStartDialogStream(0, i, 3);
            }
        }
        return;
    }
    if (frameNm % 30 || cutMode)
        return;
    if ((MUSIC_PLAYS && (soundAllFlags(0) & 0x200)) || !MUSIC_PLAYS) {
        int i = currScorePos;
        int age = 0;
        float sum = 0.0f;
        if (i == startScorePos) {
            if (numEnvironments)
                startSurroundings();
            else
                startTheme();
        } else {
            do {
                sum += worldActivityLevel[i] * ((32 - age) * (32 - age) * 0.0009765625f);
                age++;
                i--;
                if (i < 0)
                    i = 31;
            } while (i != startScorePos);
            currActivityScore = sum / age;
        }
        if (++currScorePos == 32)
            currScorePos = 0;
        worldActivityLevel[currScorePos] = 0;
        if (currScorePos == startScorePos) {
            if (++startScorePos >= 32)
                startScorePos = 0;
        }

        switch (lastMusicState) {
        case -1:
            if (currActivityScore > 1.741987f)
                startBattle();
            if (timeLastTransition < frameNm - 3600) {
                if (currActivityScore < 1.071994f && currActivityScore >= 0.0f) {
                    startTheme();
                } else if (currActivityScore >= 1.071994f && currActivityScore < 1.741987f) {
                    if (numEnvironments)
                        startSurroundings();
                    else
                        startTheme();
                }
            }
            break;
        case 0:
            if (currActivityScore > 1.741987f)
                startBattle();
            if (!(soundAllFlags(0) & 0x20)) {
                if (currActivityScore < 1.071994f && currActivityScore >= 0.0f) {
                    startAmbience();
                } else if (currActivityScore >= 1.071994f && currActivityScore < 1.741987f) {
                    if (numEnvironments)
                        startSurroundings();
                    else
                        startTheme();
                }
            }
            break;
        case 1:
            if (currActivityScore > 1.741987f)
                startBattle();
            if (!(soundAllFlags(0) & 0x20) || soundMusicVolume == 0.0f)
                startAmbience();
            break;
        case 2:
            if (currActivityScore < 0.25f)
                startAmbience();
            break;
        }
    } else {
        worldActivityLevel[currScorePos] = 0;
    }
}
