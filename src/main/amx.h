// The scripts' abstract machine (Pawn): a compiled script as it is loaded, and the machine that carries it out.
#ifndef AMX_H
#define AMX_H

struct AmxEntry {               // 0x18 bytes: a public function, a native or a public variable
    int value;                  // its address; for a native, the function that amx_Register found
    char name[0x14];
};

struct AmxHeader {
    int size;                   // 0x00
    unsigned short magic;       // 0x04: 0xF1E0
    unsigned char fileVersion;  // 0x06
    signed char version;        // 0x07: of the machine that it needs
    unsigned short flags;       // 0x08
    short entrySize;            // 0x0A: of the tables' entries: 4 and the longest name
    int cod;                    // 0x0C: where the code starts
    int dat;                    // 0x10: where it ends and the data starts
    int hea;                    // 0x14: where the data ends and the heap starts
    int stp;                    // 0x18: where the stack starts, which grows towards the heap
    int cip;                    // 0x1C
    short numPublics;           // 0x20
    int publics;                // 0x24: where the entries of the public functions are
    short numNatives;           // 0x28
    int natives;                // 0x2C
    short numLibraries;         // 0x30
    int libraries;              // 0x34
    short numPubVars;           // 0x38
    int pubVars;                // 0x3C
};

struct __amx {
    AmxHeader *base;            // 0x00
    int (*callback)(__amx *amx, int index, int *result, int *params);  // 0x04
    int (*debug)(__amx *amx);   // 0x08
    int cip;                    // 0x0C
    int frm;                    // 0x10
    int hea;                    // 0x14: the end of the heap
    int stk;                    // 0x18: the end of the stack
    int stp;                    // 0x1C: where the stack starts
    int flags;                  // 0x20
    int curline, curfile;       // 0x24, 0x28: where the program is, for the debugger
    int dbgcode;                // 0x2C
    int dbgaddr, dbgparam;      // 0x30, 0x34
    char *dbgname;              // 0x38
    int usertags[4];            // 0x3C
    void *userdata[4];          // 0x4C
    int error;                  // 0x5C: what amx_RaiseError was given
};

struct AmxNativeInfo {
    char *name;
    int (*func)(__amx *amx, int *params);
};

#endif
