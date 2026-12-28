// VIWorld::SetProfiles: the looks of the kinds of terrain. The classes are partial.

struct VIColor32 {
    unsigned char r, g, b, a;
    VIColor32(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa = 255) { r = ar; g = ag; b = ab; a = aa; }
};

struct VIColor32F {
    float r, g, b, a;
    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    VIColor32F &operator=(const VIColor32 &c)
    {
        r = c.r * (1.0f / 255.0f);
        g = c.g * (1.0f / 255.0f);
        b = c.b * (1.0f / 255.0f);
        a = c.a * (1.0f / 255.0f);
        return *this;
    }
};

struct VITerrainProfile {
    float nearClip;                 // 0x00
    float farClip;                  // 0x04
    VIColor32F color;               // 0x08
    int sky;                        // 0x18
    float density;                  // 0x1C
    int weather;                    // 0x20
    float level;                    // 0x24
};

class VIWorld {
public:
    int SetProfiles();

    int unknown0[22];
    VITerrainProfile profiles[22];  // 0x58
};

int VIWorld::SetProfiles()
{
    profiles[0].nearClip = 250.0f;
    profiles[0].farClip = 800.0f;
    profiles[0].color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    profiles[0].sky = 1;
    profiles[0].density = 1.0f;
    profiles[0].weather = 9;
    profiles[0].level = 0.0f;

    profiles[1].nearClip = 0.0f;
    profiles[1].farClip = 400.0f;
    profiles[1].color = VIColor32(210, 230, 180);
    profiles[1].sky = 1;
    profiles[1].density = 1.0f;
    profiles[1].weather = 4;
    profiles[1].level = 0.0f;

    profiles[2].nearClip = 250.0f;
    profiles[2].farClip = 800.0f;
    profiles[2].color = VIColor32(227, 247, 247);
    profiles[2].sky = 0;
    profiles[2].density = 1.0f;
    profiles[2].weather = 6;
    profiles[2].level = 0.0f;

    profiles[3].nearClip = 250.0f;
    profiles[3].farClip = 800.0f;
    profiles[3].color = VIColor32(233, 218, 166);
    profiles[3].sky = 0;
    profiles[3].density = 1.0f;
    profiles[3].weather = 3;
    profiles[3].level = 0.0f;

    profiles[4].nearClip = 150.0f;
    profiles[4].farClip = 800.0f;
    profiles[4].color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    profiles[4].sky = 2;
    profiles[4].density = 0.5f;
    profiles[4].weather = 5;
    profiles[4].level = 0.0f;

    profiles[5].nearClip = 0.0f;
    profiles[5].farClip = 400.0f;
    profiles[5].color = VIColor32(90, 140, 65);
    profiles[5].sky = 0;
    profiles[5].density = 1.0f;
    profiles[5].weather = 7;
    profiles[5].level = 0.0f;

    profiles[6].nearClip = 0.0f;
    profiles[6].farClip = 350.0f;
    profiles[6].color = VIColor32(140, 170, 120);
    profiles[6].sky = 2;
    profiles[6].density = 0.5f;
    profiles[6].weather = 10;
    profiles[6].level = 0.0f;

    profiles[7].nearClip = 250.0f;
    profiles[7].farClip = 800.0f;
    profiles[7].color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    profiles[7].sky = 1;
    profiles[7].density = 1.0f;
    profiles[7].weather = 2;
    profiles[7].level = 0.0f;

    profiles[8].nearClip = 250.0f;
    profiles[8].farClip = 800.0f;
    profiles[8].color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    profiles[8].sky = 1;
    profiles[8].density = 1.0f;
    profiles[8].weather = 1;
    profiles[8].level = 0.0f;

    profiles[9].nearClip = 0.0f;
    profiles[9].farClip = 400.0f;
    profiles[9].color = VIColor32(210, 230, 180);
    profiles[9].sky = 1;
    profiles[9].density = 1.0f;
    profiles[9].weather = 1;
    profiles[9].level = 0.0f;

    profiles[10].nearClip = 250.0f;
    profiles[10].farClip = 800.0f;
    profiles[10].color = VIColor32(227, 247, 247);
    profiles[10].sky = 0;
    profiles[10].density = 1.0f;
    profiles[10].weather = 1;
    profiles[10].level = 0.0f;

    profiles[11].nearClip = 250.0f;
    profiles[11].farClip = 800.0f;
    profiles[11].color = VIColor32(233, 218, 166);
    profiles[11].sky = 0;
    profiles[11].density = 1.0f;
    profiles[11].weather = 1;
    profiles[11].level = 0.0f;

    profiles[12].nearClip = 150.0f;
    profiles[12].farClip = 800.0f;
    profiles[12].color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    profiles[12].sky = 2;
    profiles[12].density = 0.5f;
    profiles[12].weather = 1;
    profiles[12].level = 0.0f;

    profiles[13].nearClip = 0.0f;
    profiles[13].farClip = 400.0f;
    profiles[13].color = VIColor32(90, 140, 65);
    profiles[13].sky = 0;
    profiles[13].density = 1.0f;
    profiles[13].weather = 1;
    profiles[13].level = 0.0f;

    profiles[14].nearClip = 0.0f;
    profiles[14].farClip = 350.0f;
    profiles[14].color = VIColor32(140, 170, 120);
    profiles[14].sky = 2;
    profiles[14].density = 0.5f;
    profiles[14].weather = 1;
    profiles[14].level = 0.0f;

    profiles[15].nearClip = 250.0f;
    profiles[15].farClip = 800.0f;
    profiles[15].color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    profiles[15].sky = 1;
    profiles[15].density = 1.0f;
    profiles[15].weather = 8;
    profiles[15].level = 0.0f;

    profiles[16].nearClip = 250.0f;
    profiles[16].farClip = 800.0f;
    profiles[16].color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    profiles[16].sky = 1;
    profiles[16].density = 1.0f;
    profiles[16].weather = 1;
    profiles[16].level = 0.0f;

    profiles[17].nearClip = 0.0f;
    profiles[17].farClip = 800.0f;
    profiles[17].color = VIColor32(255, 170, 170);
    profiles[17].sky = 0;
    profiles[17].density = 1.0f;
    profiles[17].weather = 3;
    profiles[17].level = 0.0f;

    profiles[18].nearClip = 0.0f;
    profiles[18].farClip = 550.0f;
    profiles[18].color = VIColor32(110, 140, 30);
    profiles[18].sky = 1;
    profiles[18].density = 1.0f;
    profiles[18].weather = 8;
    profiles[18].level = 0.0f;

    profiles[19].nearClip = 0.0f;
    profiles[19].farClip = 600.0f;
    profiles[19].color = VIColor32(255, 170, 170);
    profiles[19].sky = 2;
    profiles[19].density = 1.0f;
    profiles[19].weather = 8;
    profiles[19].level = 1.0f;

    profiles[20].nearClip = 250.0f;
    profiles[20].farClip = 800.0f;
    profiles[20].color = VIColor32(175, 200, 240);
    profiles[20].sky = 1;
    profiles[20].density = 1.0f;
    profiles[20].weather = 6;
    profiles[20].level = 0.0f;

    profiles[21].nearClip = 0.0f;
    profiles[21].farClip = 600.0f;
    profiles[21].color = VIColor32(140, 170, 160);
    profiles[21].sky = 1;
    profiles[21].density = 1.0f;
    profiles[21].weather = 7;
    profiles[21].level = 0.0f;

    return 0;
}
