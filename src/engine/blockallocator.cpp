// The pool of data blocks the connections share. The classes are partial.

struct data_block {
    int f0;                         // 0x00
    int f4;                         // 0x04
    char pad8[4];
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
    int f8;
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
