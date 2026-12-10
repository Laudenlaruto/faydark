// GameObject's operator delete (main/GameObject_2), apart from the headers.
void blockFree(void *p);

class GameObject {
public:
    void operator delete(void *p);
};

void GameObject::operator delete(void *p)
{
    blockFree(p);
}
