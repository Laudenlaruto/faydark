// VISceneDisplayElem::Compare.

class VISceneDisplayElem {
public:
    static int Compare(const void *a, const void *b);

    int mDepth;
    int mLayer;
    int mKey;
};

int VISceneDisplayElem::Compare(const void *a, const void *b)
{
    const VISceneDisplayElem *x = (const VISceneDisplayElem *)a;
    const VISceneDisplayElem *y = (const VISceneDisplayElem *)b;

    if (x->mLayer == -1) {
        if (y->mLayer != -1)
            return -1;
    } else if (y->mLayer == -1) {
        return 1;
    }
    if (x->mDepth < y->mDepth)
        return -1;
    if (x->mDepth > y->mDepth)
        return 1;
    if (x->mKey < y->mKey)
        return -1;
    return x->mKey != y->mKey;
}
