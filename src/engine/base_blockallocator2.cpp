// Base::BlockAllocator: free lists of memory blocks by size; the list's number stands in front of the block.

extern "C" {
void *__wrap_calloc(unsigned int count, unsigned int size);
void __wrap_free(void *block);
}

namespace Base {

class BlockAllocator {
public:
    BlockAllocator();
    ~BlockAllocator();
    unsigned int *getBlock(unsigned int size);
    void returnBlock(unsigned int *block);

    unsigned int *free[31];
};

BlockAllocator::BlockAllocator()
{
    for (unsigned int i = 0; i < 31; i++)
        free[i] = 0;
}

#ifdef NONMATCHING
// 51/52: a branch is a likely one in retail (0x010081D4).
unsigned int *BlockAllocator::getBlock(unsigned int size)
{
    unsigned int index = 16;
    unsigned int step = 16;
    while (step) {
        if (!(size >> index)) {
            step >>= 1;
            index -= step;
        } else if ((1u << index) < size) {
            step >>= 1;
            index += step;
        } else {
            break;
        }
    }
    index++;
    if (index < 2)
        index = 2;
    unsigned int *block;
    if (!free[index]) {
        block = (unsigned int *)__wrap_calloc((1 << index) / 4 + 2, 4);
        block[1] = index;
        block[0] = 0;
    } else {
        block = free[index];
        free[index] = (unsigned int *)*block;
        *block = 0;
    }
    return block + 2;
}
#endif

BlockAllocator::~BlockAllocator()
{
    for (unsigned int i = 0; i < 31; i++) {
        while (free[i]) {
            unsigned int *block = free[i];
            free[i] = (unsigned int *)*block;
            __wrap_free(block);
        }
    }
}

void BlockAllocator::returnBlock(unsigned int *block)
{
    if (block) {
        unsigned int *start = block - 2;
        unsigned int *index = block - 1;
        *start = (unsigned int)free[*index];
        free[*index] = start;
    }
}

}
