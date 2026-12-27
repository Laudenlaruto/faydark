// VIStringTable::GetString.

class VIStringTable {
public:
    const unsigned short *GetString(int row, int column);

    int mRows;
    int mColumns;
    int f8;
    const unsigned short **mStrings;
};

// The text at a row (counted from 1) and a column; "(null)" where there is none.
const unsigned short *VIStringTable::GetString(int row, int column)
{
    row--;
    static const unsigned short NullString[] = {'(', 'n', 'u', 'l', 'l', ')', 0};
    const unsigned short *result = NullString;
    if (row >= 0 && row < mRows && column >= 0 && column < mColumns) {
        const unsigned short *s = mStrings[row * mColumns + column];
        if (s)
            result = s;
    }
    return result;
}
