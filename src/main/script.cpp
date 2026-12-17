// Script engine (main/scriptGetGameState).
#include "script.h"

void scriptClearAllGameState()
{
    char *p = gameStateData;
    if (*p) {
        do {
            char *e = p + strlen(p);
            e[1] = 0;
            p = e + 2;
        } while (*p);
    }
}

char *scriptGameStateEntry(int index, int *value)
{
    char *p = gameStateData;
    int i = 0;
    while (*p) {
        if (i == index) {
            *value = p[strlen(p) + 1];
            return p;
        }
        i++;
        p = p + strlen(p) + 2;
    }
    return 0;
}

char scriptGetGameState(char *name)
{
    char buf[256];
    strcpy(buf, name);
    for (char *c = buf; *c; c++)
        *c = tolower(*c);
    char *p = gameStateData;
    while (*p) {
        if (strcmp(p, buf) == 0)
            return p[strlen(p) + 1];
        p = p + strlen(p) + 2;
    }
    strcpy(p, buf);
    p[strlen(p) + 1] = 0;
    return 0;
}

#ifdef NONMATCHING
// 55/62: the clamp bounds are named locals (`int lo = -128, hi = 127`), which keeps them in registers like retail's
// slt + movz (literals folded into slti + movn: 39/62). Left: the order of the argument moves around strcmp/strcpy.
void scriptSetGameState(char *name, int value)
{
    char buf[256];
    int lo = -128;
    int hi = 127;
    value = value > lo ? value : lo;
    value = value < hi ? value : hi;
    strcpy(buf, name);
    for (char *c = buf; *c; c++)
        *c = tolower(*c);
    char *p = gameStateData;
    while (*p) {
        if (strcmp(p, buf) == 0)
            goto found;
        p = p + strlen(p) + 2;
    }
    strcpy(p, buf);
found:
    p[strlen(p) + 1] = value;
}
#endif

// scriptStart's body, inlined into scriptRun and scriptActivatePostAction
static inline int startInline(char *name)
{
    if (!name)
        return -1;
    AMX *amx = curScriptPtr;
    if (!amx)
        return -1;
    int index;
    int ret = amx_FindPublic(amx, name, &index);
    if (ret) {
        if (complainFrame < drawFrameNm)
            complainFrame = drawFrameNm + 20;
        return -1;
    }
    amx_Exec(amx, &ret, index, 0, 0);
    return ret;
}

// Runs the public functions queued last frame (the list flips with scriptFrame), then makes this frame's queue current.
void scriptRun()
{
    int i = 0;
    if (nmDeferedCalls > 0) {
        int off = 0;
        char (*base)[0x50] = deferedCall[0];
        do {
            char *buf = (char *)(((scriptFrame & 1) * 0x1400 + off) + (int)base);
            off += 0x50;
            if (buf)
                startInline(buf);
            i++;
        } while (i < nmDeferedCalls);
    }
    nmDeferedCalls = nextNmDeferedCalls;
    nextNmDeferedCalls = 0;
    int *p = &scriptFrame;
    *p = *p + 1;
}

void scriptClear()
{
    nmDeferedCalls = 0;
    nextNmDeferedCalls = 0;
    scriptFrame = 0;
}

#ifdef NONMATCHING
// 1/16: retail copies the argument through v0 first (move v0,a0; move s0,v0) and tests/stores v0; ours uses a0
// directly. Everything else is identical.
// FAKEMATCH: the permuter matches it only with `script++; script--;` (pointer arithmetic on void *, needs
// -fpermissive) inside the if; block-local copies, re-deriving the pointer, chained assignments and casts
// (2026-10-24) don't produce the extra copy.
void scriptSetScript(void *script)
{
    AMX *amx = (AMX *)script;
    curScriptPtr = amx;
    if (amx) {
        amx_Init((AMX *)script, (char *)amx + 0x60);
        amxRegisterNatives(amx);
    }
}
#endif

void scriptAddDeferedCall(char *name)
{
    if (nextNmDeferedCalls < 0x40)
        strcpy(deferedCall[(scriptFrame & 1) ^ 1][nextNmDeferedCalls++], name);
}

int scriptStart(char *name)
{
    if (!name)
        return -1;
    AMX *amx = curScriptPtr;
    if (!amx)
        return -1;
    int index;
    int ret = amx_FindPublic(amx, name, &index);
    if (ret) {
        if (complainFrame < drawFrameNm)
            complainFrame = drawFrameNm + 20;
        return -1;
    }
    amx_Exec(amx, &ret, index, 0, 0);
    return ret;
}

void scriptSetPostAction(char *name)
{
    strcpy(postAction, name);
}

// Runs the script public named by the pending post action (cleared first) with scriptInPostAction set around it.
// Matched by the permuter farm: the flag's value is held in a local set before the script test.
void scriptActivatePostAction()
{
    int inPostAction;
    if (postAction[0]) {
        char name[0xD0];
        strcpy(name, postAction);
        postAction[0] = 0;
        AMX *amx = curScriptPtr;
        inPostAction = 1;
        if (amx) {
            scriptInPostAction = inPostAction;
            int index;
            int ret = amx_FindPublic(amx, name, &index);
            if (ret) {
                if (complainFrame < drawFrameNm)
                    complainFrame = drawFrameNm + 20;
            } else {
                amx_Exec(amx, &ret, index, 0, 0);
            }
        }
        scriptInPostAction = 0;
    }
}


void scriptSuperClear()
{
    nmDeferedCalls = 0;
    postAction[0] = 0;
    nextNmDeferedCalls = 0;
    scriptFrame = 0;
}

void scriptTask()
{
    for (int i = 0; i < nmDeferedCalls; i++)
        scriptStart(deferedCall[scriptFrame & 1][i]);
    nmDeferedCalls = nextNmDeferedCalls;
    nextNmDeferedCalls = 0;
    scriptFrame++;
}

void scriptInit()
{
    engineAddTask(scriptTask, 0x7D, (char *)D_00485090, 0);
    curScriptPtr = 0;
}
