// srs/VIGUISelectionGrid: the objects of a page by column and row. The classes are partial.

extern "C" void *memset(void *to, int value, unsigned int size);

class VIGUIObject {
public:
    void SetSelected(bool on);
};

class VIGUISelectionGrid {
public:
    void Init(int newWidth, int newHeight);
    void AddObject(VIGUIObject *object, int x, int y);

    int width;                      // 0x00
    int height;                     // 0x04
    int column;                     // 0x08
    int row;                        // 0x0C
    VIGUIObject ***cells;           // 0x10
};

void VIGUISelectionGrid::Init(int newWidth, int newHeight)
{
    width = newWidth;
    height = newHeight;
    cells = new VIGUIObject **[newWidth];
    for (int i = 0; i < width; i++) {
        cells[i] = new VIGUIObject *[height];
        memset(cells[i], 0, height * sizeof(VIGUIObject *));
    }
}

void VIGUISelectionGrid::AddObject(VIGUIObject *object, int x, int y)
{
    if (x >= 0 && x < width && y >= 0 && y < height && cells) {
        cells[x][y] = object;
        if (x == column && y == row)
            object->SetSelected(true);
    }
}
