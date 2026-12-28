// Base::BlockAllocator: free lists of memory blocks by size; the list's number stands in front of the block.

namespace Base {

class BlockAllocator {
public:
    BlockAllocator();
    void returnBlock(unsigned int *block);

    unsigned int *free[31];
};

BlockAllocator::BlockAllocator()
{
    for (unsigned int i = 0; i < 31; i++)
        free[i] = 0;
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
