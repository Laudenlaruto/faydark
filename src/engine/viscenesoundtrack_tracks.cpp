// VISceneSoundTrack: the pieces it plays, by the hash of their names. The class is partial.

class VISceneSoundTrack {
public:
    int SetTracks();

    int unknown0[34];
    int f88;                    // 0x88
    int f8C;                    // 0x8C
    unsigned int quiet[12];     // 0x90
    unsigned int loud[8];       // 0xC0
};

int VISceneSoundTrack::SetTracks()
{
    f88 = 0;
    f8C = 0;
    quiet[0] = 0x9A5DBACC;
    quiet[1] = 0xA5C60038;
    quiet[2] = 0xEBF2EEC3;
    quiet[3] = 0x909E78E7;
    quiet[4] = 0x92C9A8CE;
    quiet[5] = 0xA0DBE44A;
    quiet[6] = 0xB9422F46;
    quiet[7] = 0x2FEB20F5;
    quiet[8] = 0x864A0682;
    quiet[9] = 0x656F64E9;
    quiet[10] = 0xDB5AA9FB;
    quiet[11] = 0x2143B5DF;
    loud[0] = 0x42E6CF3A;
    loud[1] = 0x72F08216;
    loud[2] = 0x1ADCC066;
    loud[3] = 0x68B480A2;
    loud[4] = 0x9E562B5A;
    loud[5] = 0xCEF71F36;
    loud[6] = 0x0CE4AB35;
    loud[7] = 0xFD6FEEE9;
    return 0;
}
