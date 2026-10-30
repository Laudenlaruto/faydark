// objectRemoveString of main/GameObject, alone in a file that includes nothing: its loop compiles the retail way
// in only a few source layouts (tools/fragile.py: GCC's CSE hashes symbols by the address of their name, so any
// text before a function can change it). Here nothing before it changes when other code does.
class GameObject;
extern GameObject *objectHash[512];
extern int objectStrings;
extern const char _ctype_[];
extern "C" unsigned int strlen(const char *s);

void objectRemoveString(char *name, GameObject *obj)
{
    objectStrings--;
    int len = strlen(name);
    int h = 0;
    for (int i = 0; i < len; i++) {
        int c = name[i];
        if ((_ctype_ + 1)[c] & 1)
            c += 32;
        h += c;
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    int idx = h & 0x1ff;
    int n = 0;
    if (objectHash[idx] != obj) {
        while (1) {
            n++;
            idx = (idx + 1) & 0x1ff;
            if (n >= 523)
                return;
            if (objectHash[idx] == obj)
                break;
        }
    }
    objectHash[idx] = 0;
}
