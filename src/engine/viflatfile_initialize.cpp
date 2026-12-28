// VIFlatFile: Initialize.

extern "C" {
void *malloc(unsigned int size);
void free(void *p);
void *memcpy(void *to, const void *from, unsigned int size);
char *__wrap_strdup(const char *s);
int printf(const char *format, ...);
}

class VIFlatFile {
public:
    void Initialize(const char *newName, const char *newData, int newSize);

    char *name;                 // 0x00
    char *data;                 // 0x04
    int size;                   // 0x08
};

void VIFlatFile::Initialize(const char *newName, const char *newData, int newSize)
{
    if (newName && newData && newSize > 0) {
        if (name)
            free(name);
        name = __wrap_strdup(newName);
        if (data)
            free(data);
        data = (char *)malloc(newSize);
        memcpy(data, newData, newSize);
        size = newSize;
        printf("Adding flat file %s\n", newName);
    }
}
