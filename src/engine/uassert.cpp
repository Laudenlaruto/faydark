// srs/uassert: what a failed assertion does.
#include "../stdarg.h"

extern "C" {
struct FILE;
struct Reent {
    int error;
    FILE *in, *out, *err;
};
extern Reent *_impure_ptr;
int fprintf(FILE *file, const char *format, ...);

extern const char *_uassert_filename;
extern int _uassert_lineno;

void _uassert_set_location(const char *filename, int lineno)
{
    _uassert_filename = filename;
    _uassert_lineno = lineno;
}

void _uassert(const char *expression, const char *filename, int lineno)
{
    fprintf(_impure_ptr->err, "Assertion failed: %s, file %s, line %d\n", expression, filename, lineno);
    for (;;)
        ;
}
}
