// Small accessors of srs/VIGameOptions. The classes are partial: only the members these functions touch.

class VIGameOptions {
public:
    const char *Username() const;
    const char *Password() const;
    const char *HomeShardName() const;

    char pad0[0x10 - 0x0];
    char f10;
    char pad11[0x50 - 0x11];
    char f50;
    char pad51[0x98 - 0x51];
    char f98;
};

const char *VIGameOptions::Username() const
{
    return &f10;
}

const char *VIGameOptions::Password() const
{
    return &f50;
}

const char *VIGameOptions::HomeShardName() const
{
    return &f98;
}
