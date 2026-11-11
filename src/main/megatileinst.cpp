// Unit main/MegatileInst.

struct MegatileInstBank {
    int unk0;
    void *unk4;
    int unk8;
};

struct MegatileInst {
    int rot;  // 0x00
    int tile; // 0x04
};

void megatileInstInit(MegatileInst *inst, void *base)
{
    inst->tile = inst->tile + (int)base;
    inst->rot = inst->rot + (int)base;
}

void megatileBankInit(MegatileInstBank *bank, void *base)
{
    int count;
    void *entries;
    int offset = (int)base;
    int start = bank->unk0;
    count = bank->unk8;
    entries = ((char *)bank->unk4) + offset;
    bank->unk0 = start + offset;
    bank->unk4 = entries;
    if (count > 0) {
        int *e = (int *)entries;
        do {
            count -= 1;
            e[1] = e[1] + offset;
            e[0] = e[0] + offset;
            e = (int *)((char *)e + 0xC);
        } while (count != 0);
    }
}
