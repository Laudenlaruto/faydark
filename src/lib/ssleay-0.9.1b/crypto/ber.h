/* Faydark: RSA's: ASN.1 as a tree of items, written from retail's code; not in SSLeay */
#ifndef HEADER_BER_H
#define HEADER_BER_H

/* a BER_ITEM without the pointers to the others */
typedef struct ber_elem_st
	{
	unsigned long len;
	unsigned char *data;
	int unknownC;
	unsigned int tag;
	unsigned char type;
	unsigned char hlen;
	unsigned char flags;
	unsigned char prefix;
	} BER_ELEM;

/* starts like a BER_ELEM */
typedef struct ber_item_st
	{
	unsigned long len;		/* of the data, with the prefix byte */
	unsigned char *data;
	int unknownC;
	unsigned int tag;
	unsigned char type;		/* class and the BER_TYPE_ flags */
	unsigned char hlen;		/* size of the header */
	unsigned char flags;
	unsigned char prefix;		/* a byte in front of the data */
	struct ber_item_st *parent;
	struct ber_item_st *next;
	struct ber_item_st *child;
	} BER_ITEM;

#define BER_TYPE_CLASS		0xc0
#define BER_TYPE_CONSTRUCTED	0x20
#define BER_TYPE_RAW		0x08	/* the data has its own header */
#define BER_TYPE_UNDER		0x04	/* also has items under it */
#define BER_TYPE_INDEFINITE	0x02	/* no length, ends with an EOC */

#define BER_FLAG_MALLOCED	0x01
#define BER_FLAG_PREFIX		0x04
#define BER_FLAG_CHANGED	0x08	/* the length is to be done again */

/* has items under it */
#define BER_is_tree(it)	(((it)->type & BER_TYPE_CONSTRUCTED) || \
			 ((it)->type & BER_TYPE_UNDER))

typedef struct ber_items_sk_st
	{
	unsigned int num;
	unsigned int max;
	BER_ITEM *items;
	int flags;
	} BER_ITEMS_SK;

#define BER_SK_MALLOCED		0x01	/* the BER_ITEMS_SK itself */
#define BER_SK_GROWS		0x02

/* what the functions return, 0 if all is well */
#define BER_ERR_TAG_TOO_LONG	1
#define BER_ERR_TOO_SHORT	2
#define BER_ERR_TOO_LONG	3
#define BER_ERR_NOT_CONSTRUCTED	4
#define BER_ERR_MALLOC		5
#define BER_ERR_FULL		6
#define BER_ERR_WRONG_TAG	7
#define BER_ERR_LONG_TOO_LONG	9
#define BER_ERR_BAD_EOC		11
#define BER_ERR_LENGTH		12

int BER_ITEMS_encode(BER_ITEM *it, unsigned char *out, long *outl, unsigned long max);
int BER_ITEM_get_long(BER_ITEM *it, long *out);
void BER_ITEMS_SK_init(BER_ITEMS_SK *sk, BER_ITEM *items, int num, int max);
int BER_ITEMS_SK_get(BER_ITEMS_SK *sk, int *index);
void BER_ITEMS_append(BER_ITEM *a, BER_ITEM *b);
int BER_ITEMS_under(BER_ITEM *a, BER_ITEM *b);
int BER_ITEMS_SK_grow(BER_ITEMS_SK *sk, unsigned int n);
void BER_ITEMS_SK_free(BER_ITEMS_SK *sk);
int BER_ITEM_cmp_tag(BER_ITEM *it, unsigned int tag);
void BER_ITEM_set_all(BER_ITEM *it, int cls, unsigned int tag, unsigned char *data, unsigned int len, int type, int flags);
void BER_ITEM_set_header(BER_ITEM *it, int cls, unsigned int tag, int type);
void BER_ITEM_set_prefix_byte(BER_ITEM *it, int c);
void BER_ITEM_set_data(BER_ITEM *it, unsigned char *data, unsigned int len);
int BER_read_item(BER_ITEM *it, unsigned char *p, unsigned long len);
long BER_ITEMS_recalc_length(BER_ITEM *it);
int BER_parse(BER_ITEMS_SK *sk, unsigned char *buf, unsigned long len, long *used);
int BER_ITEM_set_long(BER_ITEM *it, long v, unsigned char *buf);

#endif
