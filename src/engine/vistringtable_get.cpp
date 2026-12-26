#ifdef NONMATCHING
// not yet matching: the small static string goes gp-relative under -G8
// VIStringTable::GetString.

class VIStringTable {
public:
    const char *GetString(int row, int column);

    int mRows;
    int mColumns;
    int f8;
    const char **mStrings;
};

const char *VIStringTable::GetString(int row, int column)
{
    static const char NullString[] = "";
    const char *result = NullString;
    row--;
    if (row >= 0 && row < mRows && column >= 0 && column < mColumns) {
        const char *s = mStrings[row * mColumns + column];
        if (s)
            result = s;
    }
    return result;
}
#endif
