// srs/VIWorld: the terrain profile at a grid cell.

class VIWorld {
public:
    int GetTerrainProfile(int x, int z) const;

    char pad0[0x18];
    int chunksX;                    // 0x18
    int chunksZ;                    // 0x1C
    char pad20[0x30 - 0x20];
    int chunkSize;                  // 0x30
    char pad34[0x54 - 0x34];
    unsigned char *profiles;        // 0x54
};

int VIWorld::GetTerrainProfile(int x, int z) const
{
    int sizeX = chunksX * chunkSize;
    int sizeZ = chunksZ * chunkSize;
    if (x < 0)
        x = 0;
    if (z < 0)
        z = 0;
    if (x > sizeX - 1)
        x = sizeX - 1;
    if (z > sizeZ - 1)
        z = sizeZ - 1;
    return profiles[x * chunksZ * chunkSize + z];
}
