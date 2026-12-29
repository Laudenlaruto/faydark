// The pool of data blocks the connections share. The classes are partial.

extern "C" void *memset(void *to, int value, unsigned int size);

struct data_block {
    int f0;                         // 0x00
    int f4;                         // 0x04
    unsigned int size;              // 0x08
    char *data;                     // 0x0C
    data_block *next;               // 0x10

    ~data_block()
    {
        if (data)
            delete[] data;
    }
};

class BlockAllocator {
public:
    data_block *getBlock();
    void returnBlock(data_block *block);
    void realloc();

    data_block *head;               // 0x00
    unsigned int limit;             // 0x04
    unsigned int size;              // 0x08
    unsigned int count;             // 0x0C
};

data_block *BlockAllocator::getBlock()
{
    if (!head)
        realloc();
    data_block *block = head;
    head = block->next;
    count--;
    block->next = 0;
    return block;
}

// Keeps the block for later, unless there are enough already.
void BlockAllocator::returnBlock(data_block *block)
{
    block->f0 = 0;
    block->f4 = 0;
    if (count >= limit) {
        delete block;
        return;
    }
    block->next = head;
    head = block;
    count++;
}

// As many blocks as the limit says, in front of those that are there.
void BlockAllocator::realloc()
{
    data_block *block = new data_block;
    data_block *first = block;
    count++;
    memset(block, 0, sizeof(data_block));
    block->data = new char[size];
    block->size = size;
    for (unsigned int i = 1; i < limit; i++) {
        block->next = new data_block;
        count++;
        block = block->next;
        memset(block, 0, sizeof(data_block));
        block->data = new char[size];
        block->size = size;
    }
    if (!head) {
        head = first;
        return;
    }
    block->next = head;
    head = first;
}
