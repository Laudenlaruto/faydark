// srs/VIAssert: what a failed assertion of the engine does.

extern "C" {
struct FILE;
struct Reent {
    int error;
    FILE *in, *out, *err;
};
extern Reent *_impure_ptr;
int fprintf(FILE *file, const char *format, ...);

void _VIAssert(const char *expression, const char *filename, int lineno)
{
    fprintf(_impure_ptr->err, "Assertion failed: %s, file %s, line %d\n", expression, filename, lineno);
    for (;;)
        ;
}
}
