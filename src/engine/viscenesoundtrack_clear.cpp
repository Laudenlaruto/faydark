// VISceneSoundTrack: Clear.

class VISceneSoundTrack {
public:
    struct Layer {
        int state;              // 0x00
        unsigned long time;     // 0x08
        float from;             // 0x10
        float to;               // 0x14
        int f18;                // 0x18
        int f1C;                // 0x1C
        int f20;                // 0x20
        int track;              // 0x24

        void Clear()
        {
            state = 0;
            time = 0;
            from = 0.0f;
            to = 0.0f;
            f18 = -1;
            f1C = -1;
            f20 = 0;
            track = -1;
        }
    };

    int Clear();

    int on;                     // 0x00
    float volume;               // 0x04
    int f08;                    // 0x08
    unsigned long fadeTime;     // 0x10
    unsigned long f18;          // 0x18
    int f20;                    // 0x20
    int f24;                    // 0x24
    unsigned long f28;          // 0x28
    float f30;                  // 0x30
    Layer layers[2];            // 0x38
};

int VISceneSoundTrack::Clear()
{
    on = 1;
    volume = 1.0f;
    f08 = -1;
    fadeTime = 15000;
    f18 = 0;
    f20 = -1;
    f24 = -1;
    f28 = 0;
    f30 = 1.0f;
    layers[0].Clear();
    layers[1].Clear();
    return 0;
}
