// Small members of srs/VIGUISelectionGrid. The classes are partial: only the members these functions touch.

class VIGUISelectionGrid {
public:
    void *GetSelectedObject();

    char pad0[0x8];
    int row;                    // 0x08
    int column;                 // 0x0C
    void ***objects;            // 0x10
};

void *VIGUISelectionGrid::GetSelectedObject()
{
    void *r = 0;
    if (objects)
        r = objects[row][column];
    return r;
}
