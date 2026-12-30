/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "r_eitem.h"

R_EITEM *R_EITEM_new()
	{
	R_EITEM *ret;

	ret=(R_EITEM *)Malloc(sizeof(R_EITEM));
	if (ret == NULL) return(NULL);
	memset(ret,0,sizeof(R_EITEM));
	ret->flags=R_EITEM_FLAG_MALLOCED;
	return(ret);
	}

void R_EITEM_init(R_EITEM *item)
	{
	memset(item,0,sizeof(R_EITEM));
	}

int R_EITEM_set(R_EITEM *item, int type, int id, unsigned char *data, int len, int flags)
	{
	unsigned char *p;

	if ((flags & R_EITEM_FLAG_DATA) && (data != NULL) && (len != 0))
		{
		p=(unsigned char *)Malloc(len);
		if (p == NULL) return(1);
		memcpy(p,data,len);
		if ((item->data != NULL) && (item->flags & R_EITEM_FLAG_DATA))
			Free(item->data);
		item->data=p;
		item->flags|=R_EITEM_FLAG_DATA;
		}
	else
		{
		if ((item->data != NULL) && (item->flags & R_EITEM_FLAG_DATA))
			Free(item->data);
		item->data=data;
		item->flags&= ~R_EITEM_FLAG_DATA;
		}
	item->type=type;
	item->id=id;
	item->len=len;
	item->unknown8=0;
	return(0);
	}

int R_EITEM_copy(R_EITEM *to, R_EITEM *from, int flags)
	{
	int f,ret;

	if ((from->flags & R_EITEM_FLAG_DATA) || (flags & R_EITEM_FLAG_DATA))
		f=R_EITEM_FLAG_DATA;
	else
		f=0;
	ret=R_EITEM_set(to,from->type,from->id,from->data,from->len,f);
	to->unknown8=from->unknown8;
	return(ret);
	}

R_EITEMS *R_EITEMS_dup(R_EITEMS *to, R_EITEMS *from, int flags)
	{
	R_EITEMS *ret;
	int i;

	if (to == NULL)
		{
		if ((ret=R_EITEMS_new()) == NULL) return(NULL);
		}
	else
		ret=to;
	for (i=0; i<from->num; i++)
		{
		if ((from->items[i] != NULL) && R_EITEMS_add_item(ret,from->items[i],flags))
			goto err;
		}
	return(ret);
err:
	R_EITEMS_free(ret);
	return(NULL);
	}

void R_EITEM_free(R_EITEM *item)
	{
	if ((item->flags & R_EITEM_FLAG_DATA) && (item->data != NULL))
		Free(item->data);
	if (item->flags & R_EITEM_FLAG_MALLOCED)
		Free(item);
	}

R_EITEMS *R_EITEMS_new()
	{
	R_EITEMS *ret;

	ret=(R_EITEMS *)Malloc(sizeof(R_EITEMS));
	if (ret == NULL) return(NULL);
	memset(ret,0,sizeof(R_EITEMS));
	ret->flags=R_EITEM_FLAG_MALLOCED;
	return(ret);
	}

void R_EITEMS_free(R_EITEMS *items)
	{
	int i;

	for (i=0; i<items->num; i++)
		R_EITEM_free(items->items[i]);
	if (items->items != NULL)
		{
		Free(items->items);
		items->items=NULL;
		}
	if (items->block != NULL)
		Free(items->block);
	if (items->flags & R_EITEM_FLAG_MALLOCED)
		Free(items);
	}

int R_EITEMS_add(R_EITEMS *items, int type, int id, int unknown8, unsigned char *data, int len, int flags)
	{
	R_EITEM item;

	flags&= ~R_EITEM_FLAG_NO_COPY;
	item.type=type;
	item.id=id;
	item.len=len;
	item.data=data;
	item.unknown8=unknown8;
	item.flags=flags;
	return(R_EITEMS_add_item(items,&item,flags));
	}

static int R_EITEMS_grow(R_EITEMS *items, int max);

int R_EITEMS_add_item(R_EITEMS *items, R_EITEM *item, int flags)
	{
	R_EITEM *a;
	int ret;

	if (flags & R_EITEM_FLAG_REPLACE)
		R_EITEMS_delete(items,item->type,item->id,0);
	if (items->max <= items->num)
		{
		if ((ret=R_EITEMS_grow(items,items->num+4)) != 0)
			return(ret);
		}
	if (!(flags & R_EITEM_FLAG_NO_COPY))
		{
		if ((a=R_EITEM_new()) == NULL)
			return(1);
		if ((ret=R_EITEM_copy(a,item,flags)) != 0)
			return(ret);
		item=a;
		}
	items->items[items->num++]=item;
	return(0);
	}

int R_EITEMS_delete(R_EITEMS *items, int type, int id, int unknown)
	{
	int i,num,index=0;
	R_EITEM *item;

	i=R_EITEMS_find_item(items,type,id,&index,&item,0);
	if (i != 0) return(i);
	R_EITEM_free(item);
	num=items->num-1;
	for (i=index-1; i<num; i++)
		items->items[i]=items->items[i+1];
	items->num--;
	return(0);
	}

int R_EITEMS_find_item(R_EITEMS *items, int type, int id, int *index, R_EITEM **item, int flags)
	{
	int i,num,start,id_ok,type_ok;
	R_EITEM *it;

	if ((items == NULL) || ((i=items->num) == 0))
		{
		*item=NULL;
		return(1);
		}
	start=0;
	if (index != NULL) start= *index;
	if (start > items->num) start=items->num-1;
	num=i;
	type_ok=(type == 0);
	id_ok=(id == 0);
	i=start;
	do	{
		if (type_ok || id_ok) break;
		if (i >= num)
			{
			if (!(flags & R_EITEM_FLAG_WRAP)) break;
			i=0;
			flags&= ~R_EITEM_FLAG_WRAP;
			}
		it=items->items[i];
		if ((type == it->type) && (id == it->id))
			{
			id_ok=1;
			type_ok=1;
			break;
			}
		i++;
		} while (i != start);
	if (type_ok && id_ok)
		{
		*item=items->items[i];
		if (index != NULL)
			*index=i+1;
		return(0);
		}
	*item=NULL;
	return(1);
	}

int R_EITEMS_check_list(R_EITEMS *items, int type, int *ids)
	{
	int index=0,ret;
	R_EITEM *item;

	for (; *ids != 0; ids++)
		{
		ret=R_EITEMS_find_item(items,type,*ids,&index,&item,R_EITEM_FLAG_WRAP);
		if (ret != 0) return(ret);
		}
	return(0);
	}

int R_EITEMS_compact(R_EITEMS *items, int flags)
	{
	int i,len=0;
	R_EITEM *item,**a;
	unsigned char *p,*block;

	a=items->items;
	for (i=0; i<items->num; i++)
		{
		if (a[i]->data != NULL)
			len+=a[i]->len;
		}
	p=(unsigned char *)Malloc(len);
	if (p == NULL) return(2);
	block=p;
	for (i=0; i<items->num; i++)
		{
		item=a[i];
		if ((item->data != NULL) && (item->len != 0))
			{
			memcpy(p,item->data,item->len);
			if (item->flags & R_EITEM_FLAG_DATA)
				Free(item->data);
			item->data=p;
			item->flags&= ~R_EITEM_FLAG_DATA;
			p+=item->len;
			}
		}
	if (items->block != NULL)
		Free(items->block);
	items->block=block;
	return(0);
	}

static int R_EITEMS_grow(R_EITEMS *items, int max)
	{
	R_EITEM **p;

	if (items->max >= max) return(0);
	if (max <= 0) return(0);
	if (items->items == NULL)
		p=(R_EITEM **)Malloc(max*sizeof(R_EITEM *));
	else
		p=(R_EITEM **)Realloc((char *)items->items,max*sizeof(R_EITEM *),
			items->max*sizeof(R_EITEM *));
	if (p == NULL) return(1);
	items->items=p;
	items->max=max;
	return(0);
	}
