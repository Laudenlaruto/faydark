// Small accessors of srs/VIGUIPageBuilder. The classes are partial: only the members these functions touch.
class VIWndGenericRenderer;

class VIGUIPageBuilder {
public:
    VIGUIPageBuilder(VIWndGenericRenderer * a0);

    int f0;
    int f4;
    VIWndGenericRenderer *f8;
};

VIGUIPageBuilder::VIGUIPageBuilder(VIWndGenericRenderer * a0)
{
    f0 = 0;
    f8 = a0;
    f4 = 0;
}
