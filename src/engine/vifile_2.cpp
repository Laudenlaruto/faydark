// Small accessors of srs/VIFile_2. The classes are partial: only the members these functions touch.
#include "vifile.h"

long VIFile::Tell()
{
    return position;
}

int VIFile::AsynchAlignment()
{
    return 2048;
}

VIFile::~VIFile()
{
    Close();
}

void VIFile::EnableIopStreaming(int enable)
{
    sIopStream = enable;
}

int VIFile::IsIopStreamingEnabled()
{
    return sIopStream;
}
