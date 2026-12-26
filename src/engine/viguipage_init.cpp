// VIGUIPage::Init.

extern "C" void *memset(void *s, int c, unsigned int n);

class VIWndGenericRenderer;

struct VIGUIGrid {
    int width;
    int height;
    int f8;
    int fC;
    int **cells;

    void Init(int w, int h)
    {
        int i;

        width = w;
        height = h;
        cells = new int *[w];
        for (i = 0; i < width; i++) {
            cells[i] = new int[height];
            memset(cells[i], 0, height * sizeof(int));
        }
    }
};

class VIGUIPage {
public:
    void Init(VIWndGenericRenderer *renderer, int width, int height);

    char pad0[0x4C];
    VIGUIGrid mGrid;
    int f60;
    VIWndGenericRenderer *mRenderer;
};

void VIGUIPage::Init(VIWndGenericRenderer *renderer, int width, int height)
{
    mRenderer = renderer;
    mGrid.Init(width, height);
}
