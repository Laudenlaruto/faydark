// Feature and expansion flag accessors.
extern unsigned int gExpansionFlags;
extern unsigned int sFeatureFlags;

#ifdef NONMATCHING
// matches with -G0 only (engine is built with -G8).
unsigned int VIGetExpansionFlags()
{
    return gExpansionFlags;
}
#endif

#ifdef NONMATCHING
// matches with -G0 only.
void VISetExpansionFlags(unsigned int flags)
{
    gExpansionFlags = flags;
}
#endif

#ifdef NONMATCHING
// matches with -G0 only.
void VISetFeatureFlags(unsigned int flags)
{
    sFeatureFlags = flags;
}
#endif
