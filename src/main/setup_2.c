/* main/setup_2: kernel entry patching (the syscall wrappers setup/Copy/GetEntryAddress are handwritten asm). */

int kCopy(unsigned int *dst, unsigned int *src, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n >> 2; i++)
        *dst++ = *src++;
    return 0;
}
