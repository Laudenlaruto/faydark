/* main/default_terminate: GCC 2.96 exception runtime (exception.c), C. */

extern void abort(void);

/* header of a language-specific exception table (only the fields read here) */
typedef struct {
    void *pad00;
    short language;             /* 0x04 */
    short version;              /* 0x06 */
} exception_table;

extern void *eh_context_specific(void);

/* a static in the original; reached as an array of unknown size (no gp-relative access, like retail) */
extern void *(*get_eh_context[])(void);

void __default_terminate(void) { abort(); }

void __empty(void) {}

void eh_threads_initialize(void) { get_eh_context[0] = eh_context_specific; }

int __get_eh_table_version(exception_table *table) { return table->version; }

int __get_eh_table_language(exception_table *table) { return table->language; }

void __unwinding_cleanup(void) {}

extern int GetThreadId(void);
extern void *new_eh_context(void);
extern void __wrap_free(void *p);
extern void *key_value[];

/* the exception context of the running thread, made on first use */
void *eh_context_specific(void)
{
    void **t = key_value;
    void *r = t[GetThreadId()];
    if (!r) {
        void *old;
        r = new_eh_context();
        old = t[GetThreadId()];
        if (old)
            __wrap_free(old);
        t[GetThreadId()] = r;
    }
    return r;
}
