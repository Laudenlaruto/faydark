// VIConsole::GetInput: keys and the pad take turns. The classes are partial.

extern "C" void *memset(void *to, int value, unsigned int size);

struct VIConsoleKey;

struct VIConsolePad {
    int unknown0;
    int state[20];              // 0x04
};

class VIPad {
public:
    int Read(VIConsolePad &pad);

    int unknown0[24];
};

class VIKeyboard {
public:
    int Read(VIConsoleKey &key);

    int unknown0[134];
};

class VIConsole {
public:
    enum { INPUT_KEY = 2, INPUT_PAD = 4 };

    int GetInput(int *type, void *data, int size);

    VIPad pad;                  // 0x00
    VIKeyboard keyboard;        // 0x60
    int padConnected;           // 0x278
    int readKeys;               // 0x27C
    int readPad;                // 0x280
};

// Matched by the permuter farm (4 changed lines from the draft).
int VIConsole::GetInput(int * type, void * data, int size) {
    int found = 0;
    if (readKeys == 1) {
        if (keyboard . Read(* ((VIConsoleKey *) data)) == 1) {
            * type = INPUT_KEY;
            found = 1;
        }
        else {
            readKeys = 1;
            readKeys = 0;
        }
    }
    else {
        readKeys = 1;
    }
    if (!found) {
        if (readPad == 1) {
            VIConsolePad * state = (VIConsolePad *) data;
            if (!pad . Read(* state)) {
                memset(state->state, 0, sizeof(state->state));
                padConnected = 0;
            }
            else {
                padConnected = 1;
            }
            * type = INPUT_PAD;
            found = 1;
            readPad = 0;
        }
        else {
            readPad = 1;
        }
    }
    return !found;
}
