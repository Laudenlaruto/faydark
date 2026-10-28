/* main/set_sreg: Sony SDK (libsif) helpers. */

/* a SIF command packet / receive buffer; only the fields used here */
typedef struct {
    int pad00[2];
    int dest;                   /* 0x08 */
    int pad0C;
    int src;                    /* 0x10 */
} sif_addr;

extern char _data_table_008DEA18[];     /* SIF data table, no C name known */

void _change_addr(sif_addr *from, sif_addr *to) { to->dest = from->src; }

void *sceSifGetDataTable(void) { return _data_table_008DEA18; }
