// VIGUIPage: a new object, in the order of depth and in the grid of what can be selected. The classes are partial.
#include "vicontainers.h"

class VIGUIObject {
public:
    int GetDepthLevel();
    void SetSelected(bool on);

    int unknown0;
};

class VIGUISelectionGrid {
public:
    void Set(int column, int row, VIGUIObject *object)
    {
        if (column >= 0 && column < columns && row >= 0 && row < rows && cells) {
            cells[column][row] = object;
            if (column == currentColumn && row == currentRow)
                object->SetSelected(true);
        }
    }

    int columns;                // 0x00
    int rows;                   // 0x04
    int currentColumn;          // 0x08
    int currentRow;             // 0x0C
    VIGUIObject ***cells;       // 0x10
};

class VIGUIPage {
public:
    void AddGUIObject(VIGUIObject *object, int column, int row);
    void Insert(VIGUIObject *object)
    {
        if (object) {
            objects.Size();
            int depth = object->GetDepthLevel();
            int i;
            for (i = objects.Begin(); i != objects.End(); i = objects.Next(i)) {
                if (*(VIGUIObject **)i && depth < (*(VIGUIObject **)i)->GetDepthLevel())
                    break;
            }
            objects.Insert(object, i);
        }
    }

    char name[64];              // 0x00
    VIList<VIGUIObject *> objects;  // 0x40
    VIGUISelectionGrid grid;    // 0x4C
};

void VIGUIPage::AddGUIObject(VIGUIObject *object, int column, int row)
{
    Insert(object);
    grid.Set(column, row, object);
}
