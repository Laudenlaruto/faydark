// srs/VISceneQuery.

class VISceneQuery {
public:
    int Object(int index);
    char unknown0[0xC];
    int *objects;
};

int VISceneQuery::Object(int index)
{
    int *p = &objects[index]; return *p;
}
