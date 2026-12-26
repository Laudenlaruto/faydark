// Small accessors of srs/VIMemCardStatus. The classes are partial: only the members these functions touch.

int VIMemCardIsPrepared()
{
    return 1;
}

extern char sProductId[];

const char *VIMemCardProductId()
{
    return sProductId;
}
