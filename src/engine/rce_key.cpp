// srs/route_cache: where an entry's tree keys are.

int rce_get_key_offset(int index)
{
    int offset = -1;
    switch (index) {
    case 0:
        offset = 40;
        break;
    case 1:
        offset = 46;
        break;
    case 2:
        offset = 52;
        break;
    }
    return offset;
}
