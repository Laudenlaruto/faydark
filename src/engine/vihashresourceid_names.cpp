// The IDs of pictures: a hash of the name that their source had.

extern "C" unsigned int VIHashResourceID(const char *name);

class VIString {
public:
    static int snprintf(char *text, int size, const char *format, ...);
};

#ifdef NONMATCHING
// 40/41: one lui in another place.
unsigned int VIHashResourceID_Icon(const char *name)
{
    char format[] = "P:\\studio\\eqps2\\Game_Assets\\UI\\%s.tga";
    char path[512];
    VIString::snprintf(path, sizeof(path), format, name);
    return VIHashResourceID(path);
}
#endif

#ifdef NONMATCHING
// 44/45: as above.
unsigned int VIHashResourceID_ItemIcon(const char *name)
{
    char format[] = "P:\\studio\\eqps2\\Game_Assets\\Item_Icons\\%s.tga";
    char path[512];
    VIString::snprintf(path, sizeof(path), format, name);
    return VIHashResourceID(path);
}
#endif
