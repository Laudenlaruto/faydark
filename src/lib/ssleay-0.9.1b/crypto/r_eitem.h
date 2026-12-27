/* Faydark: RSA's list of typed pieces of data (numbers of a key...), written from retail's code */
#ifndef HEADER_R_EITEM_H
#define HEADER_R_EITEM_H

typedef struct r_eitem_st
	{
	int type;
	int id;
	int unknown8;
	unsigned char *data;
	int len;
	int flags;
	} R_EITEM;

typedef struct r_eitems_st
	{
	int unknown0;
	int num;
	int max;
	R_EITEM **items;
	unsigned char *block;	/* the data of all items after R_EITEMS_compact() */
	int flags;
	} R_EITEMS;

#define R_EITEM_FLAG_MALLOCED	0x01
#define R_EITEM_FLAG_DATA	0x02	/* the data is the item's own */
#define R_EITEM_FLAG_WRAP	0x04	/* find: go on from the start */
#define R_EITEM_FLAG_NO_COPY	0x08
#define R_EITEM_FLAG_REPLACE	0x10

R_EITEM *R_EITEM_new(void);
void R_EITEM_init(R_EITEM *item);
int R_EITEM_set(R_EITEM *item, int type, int id, unsigned char *data, int len, int flags);
int R_EITEM_copy(R_EITEM *to, R_EITEM *from, int flags);
void R_EITEM_free(R_EITEM *item);
R_EITEMS *R_EITEMS_dup(R_EITEMS *to, R_EITEMS *from, int flags);
R_EITEMS *R_EITEMS_new(void);
void R_EITEMS_free(R_EITEMS *items);
int R_EITEMS_add(R_EITEMS *items, int type, int id, int unknown8, unsigned char *data, int len, int flags);
int R_EITEMS_add_item(R_EITEMS *items, R_EITEM *item, int flags);
int R_EITEMS_delete(R_EITEMS *items, int type, int id, int unknown);
int R_EITEMS_find_item(R_EITEMS *items, int type, int id, int *index, R_EITEM **item, int flags);
int R_EITEMS_check_list(R_EITEMS *items, int type, int *ids);
int R_EITEMS_compact(R_EITEMS *items, int flags);

#endif
