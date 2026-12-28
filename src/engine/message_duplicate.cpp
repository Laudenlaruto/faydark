// srs/message: copies of messages, and where their list keys are.

#define uassert(expression) if (!(expression)) _uassert(#expression, "../drdp/message.cpp", __LINE__)

struct message_t {
    char pad0[48];
    int size;                   // 0x30
    char pad34[72 - 52];        // the data follows
};

extern "C" {
void *malloc(unsigned int size);
void *memcpy(void *to, const void *from, unsigned int size);
void _uassert(const char *expression, const char *filename, int lineno);
}

int message_duplicate(message_t **copy, message_t *message)
{
    *copy = 0;
    int result;
    message_t *duplicate = (message_t *)malloc(message->size + sizeof(message_t));
    if (!duplicate) {
        result = -2;
    } else {
        memcpy(duplicate, message, message->size + sizeof(message_t));
        result = 0;
        *copy = duplicate;
    }
    return result;
}

int message_get_key_offset(int index)
{
    int offset = -1;
    switch (index) {
    case 0:
        offset = 52;
        break;
    default:
#line 397
        uassert(!"unknown key index");
    }
    return offset;
}
