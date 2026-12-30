/* crypto/asn1/ber.c */
/* Faydark: RSA's own, written from retail's code; not in SSLeay */
#include <stdio.h>
#include "cryptlib.h"
#include "asn1.h"
#include "ber.h"

static int put_header(unsigned char *out, BER_ITEM *it);
static int header_length(BER_ITEM *it);

int BER_ITEMS_encode(BER_ITEM *items, unsigned char *out, long *outl, unsigned long max)
	{
	BER_ITEM *it=items;
	unsigned char *start=out,*end=out+max;
	int up=0;
	long len;

	for (;;)
		{
		if (!up)
			{
			if (it->flags & BER_FLAG_CHANGED) return(BER_ERR_LENGTH);
			if (out+it->len+it->hlen > end) return(BER_ERR_TOO_SHORT);
			if (!(it->type & BER_TYPE_RAW))
				out+=put_header(out,it);
			len=it->len;
			if ((it->flags & BER_FLAG_PREFIX) && (len != 0))
				{
				*(out++)=it->prefix;
				len--;
				}
			if (!(it->type & BER_TYPE_RAW) && BER_is_tree(it))
				{
				if (it->child != NULL)
					{
					it=it->child;
					continue;
					}
				}
			else if (len != 0)
				{
				memcpy(out,it->data,(int)len);
				out+=len;
				}
			}
		if (it->next != NULL)
			{
			it=it->next;
			up=0;
			}
		else
			{
			it=it->parent;
			up=1;
			}
		if (it == NULL) break;
		}
	*outl=out-start;
	return(0);
	}

static int put_header(unsigned char *out, BER_ITEM *it)
	{
	unsigned char *p=out,*l;
	unsigned int tag=it->tag;
	unsigned long len;
	int n,type;

	type=it->type & 0xe0;
	if (tag < 0x1f)
		*(p++)=type|tag;
	else
		{
		type|=0x1f;
		*(p++)=type;
		if (tag >= 0x4000)
			*(p++)=(tag>>14)&0x7f;
		if (tag >= 0x80)
			*(p++)=(tag>>7)&0x7f;
		*(p++)=tag&0x7f;
		}
	len=it->len;
	if (it->type & BER_TYPE_INDEFINITE)
		*(p++)=80;	/* decimal: retail has 0x50 */
	else if (len < 0x80)
		*(p++)=len;
	else
		{
		l=p++;
		n=1;
		if (len > 0xffffffL)
			{
			*(p++)=len>>24;
			n++;
			}
		if (len > 0xffffL)
			{
			*(p++)=len>>16;
			n++;
			}
		if (len > 0xffL)
			{
			*(p++)=len>>8;
			n++;
			}
		*(p++)=len;
		*l=n|0x80;
		}
	return(p-out);
	}

int BER_ITEM_get_long(BER_ITEM *it, long *out)
	{
	int ret;
	unsigned int n,i;
	unsigned char *p;
	int c;
	long v;

	if ((ret=BER_ITEM_cmp_tag(it,V_ASN1_INTEGER)) != 0) return(ret);
	i=(it->flags & BER_FLAG_PREFIX)?1:0;
	n=it->len;
	if (n == 0)
		{
		*out=0;
		return(0);
		}
	if (n > 8) return(BER_ERR_LONG_TOO_LONG);
	p=it->data;
	if (i)
		c=it->prefix;
	else
		c= *(p++);
	v=(c & 0x80)?-256:0;
	v|=c;
	for (i=1; i<n; i++)
		{
		c= *(p++);
		v=(v<<8)|c;
		}
	*out=v;
	return(0);
	}

void BER_ITEMS_SK_init(BER_ITEMS_SK *sk, BER_ITEM *items, int num, int max)
	{
	sk->num=num;
	sk->max=max;
	if (items == NULL)
		sk->flags=BER_SK_GROWS;
	else
		sk->flags=0;
	sk->items=items;
	}

int BER_ITEMS_SK_get(BER_ITEMS_SK *sk, int *index)
	{
	int ret;
	BER_ITEM *it;

	if (sk->num >= sk->max)
		{
		if ((ret=BER_ITEMS_SK_grow(sk,(sk->num+2)*2)) != 0)
			return(ret);
		}
	*index=sk->num;
	it= &(sk->items[sk->num]);
	sk->num++;
	memset(it,0,sizeof(BER_ITEM));
	return(0);
	}

void BER_ITEMS_append(BER_ITEM *a, BER_ITEM *b)
	{
	b->parent=a->parent;
	if (b->parent != NULL)
		b->parent->flags|=BER_FLAG_CHANGED;
	b->next=a->next;
	a->next=b;
	}

int BER_ITEMS_under(BER_ITEM *a, BER_ITEM *b)
	{
	if (!BER_is_tree(a)) return(BER_ERR_NOT_CONSTRUCTED);
	b->parent=a;
	b->next=a->child;
	a->child=b;
	a->flags|=BER_FLAG_CHANGED;
	return(0);
	}

/* the items may move, the pointers between them go with them */
#define MOVE(p) \
	it=(p); \
	if ((it >= old) && (it <= end)) \
		{ \
		it= &(items[it-old]); \
		(p)=it; \
		}

int BER_ITEMS_SK_grow(BER_ITEMS_SK *sk, unsigned int n)
	{
	BER_ITEM *items,*old,*end,*it;
	unsigned int i;
	int moved;

	if (sk->num >= n) return(0);
	if (sk->flags & BER_SK_GROWS)
		{
	if (sk->items == NULL)
		{
		moved=0;
		items=(BER_ITEM *)Malloc(n*sizeof(BER_ITEM));
		memset(items,0,n*sizeof(BER_ITEM));
		}
	else
		{
		moved=1;
		items=(BER_ITEM *)R_realloc(sk->items,n*sizeof(BER_ITEM),
			sk->max*sizeof(BER_ITEM));
		memset(&(items[sk->max]),0,(n-sk->max)*sizeof(BER_ITEM));
		}
	if (items == NULL) return(BER_ERR_MALLOC);
	old=sk->items;
	if ((old != items) && moved)
		{
		end= &(old[sk->num]);
		for (i=0; i<sk->num; i++)
			{
			MOVE(items[i].parent)
			MOVE(items[i].next)
			MOVE(items[i].child)
			}
		}
	sk->max=n;
	sk->items=items;
		return(0);
		}
	return(BER_ERR_FULL);
	}

void BER_ITEMS_SK_free(BER_ITEMS_SK *sk)
	{
	unsigned int i;

	for (i=0; i<sk->max; i++)
		{
		if ((sk->items[i].data != NULL) &&
			(sk->items[i].flags & BER_FLAG_MALLOCED))
			{
			Free(sk->items[i].data);
			sk->items[i].data=NULL;
			}
		}
	if ((sk->flags & BER_SK_GROWS) && (sk->items != NULL))
		{
		Free(sk->items);
		sk->items=NULL;
		}
	sk->num=0;
	if (sk->flags & BER_SK_MALLOCED)
		Free(sk);
	}

int BER_ITEM_cmp_tag(BER_ITEM *it, unsigned int tag)
	{
	if (it->tag != tag) return(BER_ERR_WRONG_TAG);
	if (it->type & BER_TYPE_CLASS) return(BER_ERR_WRONG_TAG);
	if (((tag == V_ASN1_SEQUENCE) || (tag == V_ASN1_SET)) !=
		((it->type & BER_TYPE_CONSTRUCTED)?1:0))
		return(BER_ERR_WRONG_TAG);
	return(0);
	}

void BER_ITEM_set_all(BER_ITEM *it, int cls, unsigned int tag, unsigned char *data, unsigned int len, int type, int flags)
	{
	BER_ITEM_set_header(it,cls,tag,type);
	BER_ITEM_set_data(it,data,len);
	it->flags|=flags;
	}

void BER_ITEM_set_header(BER_ITEM *it, int cls, unsigned int tag, int type)
	{
	cls&=BER_TYPE_CLASS;
	type&=0x2f;
	it->type=cls|type;
	it->flags|=BER_FLAG_CHANGED;
	if ((cls == 0) && ((tag == V_ASN1_SEQUENCE) || (tag == V_ASN1_SET)))
		it->type|=BER_TYPE_CONSTRUCTED;
	it->tag=tag;
	}

void BER_ITEM_set_prefix_byte(BER_ITEM *it, int c)
	{
	if (!(it->flags & BER_FLAG_PREFIX))
		{
		it->flags|=BER_FLAG_PREFIX;
		it->len++;
		}
	it->prefix=c;
	}

void BER_ITEM_set_data(BER_ITEM *it, unsigned char *data, unsigned int len)
	{
	it->data=data;
	it->flags|=BER_FLAG_CHANGED;
	it->len=len;
	}

int BER_read_item(BER_ITEM *it, unsigned char *p, unsigned long len)
	{
	unsigned int i,tag,n;
	int c,b;
	unsigned long l;

	if (len < 2) return(BER_ERR_TOO_SHORT);
	i=0;
	c=p[i++];
	it->type=c & 0xe0;
	tag=c & 0x1f;
	if (tag == 0x1f)
		{
		int d;

		if (i >= len) return(BER_ERR_TOO_SHORT);
		n=0;
		d=p[i++];
		b=d & 0x80;
		tag=d & 0x7f;
		while (!b)	/* the wrong way round, but that is what retail has */
			{
			n+=7;
			if (n > 32) return(BER_ERR_TAG_TOO_LONG);
			tag<<=7;
			if (i >= len) return(BER_ERR_TOO_SHORT);
			b=p[i++];
			tag|=b & 0x7f;
			b&=0x80;
			}
		}
	it->tag=tag;
	if (i >= len) return(BER_ERR_TOO_SHORT);
	l=p[i++];
	if (l & 0x80)
		{
		l&=0x7f;
		if (l == 0)
			{
			it->type|=BER_TYPE_INDEFINITE;
			it->flags|=BER_FLAG_CHANGED;
			}
		else
			{
			if (l > 8) return(BER_ERR_TOO_LONG);
			if (i+l >= len) return(BER_ERR_TOO_SHORT);
			n=l;
			l=p[i++];
			while (--n)
				l=(l<<8)|p[i++];
			}
		}
	it->len=l;
	it->data= &(p[i]);
	it->hlen=i;
	return(0);
	}

long BER_ITEMS_recalc_length(BER_ITEM *it)
	{
	long total=0;
	int up=0;

	for (;;)
		{
		if (!up && !(it->type & BER_TYPE_RAW) && BER_is_tree(it))
			{
			if (it->flags & BER_FLAG_PREFIX)
				it->len=1;
			else
				it->len=0;
			it->hlen=0;
			if (it->child != NULL)
				{
				it=it->child;
				continue;
				}
			}
		if (it->type & BER_TYPE_RAW)
			it->hlen=0;
		else
			it->hlen=header_length(it);
		it->flags&= ~BER_FLAG_CHANGED;
		if (it->parent != NULL)
			it->parent->len+=it->hlen+it->len;
		else
			total+=it->len+it->hlen;
		if (it->next != NULL)
			{
			it=it->next;
			up=0;
			}
		else
			{
			it=it->parent;
			up=1;
			}
		if (it == NULL) break;
		}
	return(total);
	}

static int header_length(BER_ITEM *it)
	{
	int n=1;
	unsigned int len;

	if (it->tag >= 0x1f)
		{
		if (it->tag < 0x80)
			n=2;
		else
			n=(it->tag < 0x4000)?3:4;
		}
	len=it->len;
	if (it->type & BER_TYPE_INDEFINITE)
		n++;
	else if (len < 0x80)
		n++;
	else if (len < 0x100)
		n+=2;
	else if (len < 0x10000)
		n+=3;
	else if (len < 0x1000000)
		n+=4;
	else
		n+=5;
	return(n);
	}

int BER_parse(BER_ITEMS_SK *sk, unsigned char *buf, unsigned long len, long *used)
	{
	unsigned char *p=buf,*end=p+len,*all=end;
	BER_ITEM *it=NULL,*n,*up;
	int ret=1,indef=0,down=1,cur= -1;
	int index,cons,ind;

	/* ret: 1 there is more here, 2 this one is at its end */
	for (;;)
		{
		switch (ret)
			{
		case 1:
			/* the next item */
			if ((ret=BER_ITEMS_SK_get(sk,&index)) != 0) goto done;
			n= &(sk->items[index]);
			if ((ret=BER_read_item(n,p,end-p)) != 0) goto done;
			p+=n->hlen;
			ind=n->type & BER_TYPE_INDEFINITE;
			cons=n->type & BER_TYPE_CONSTRUCTED;
			if (cur == -1)
				it=NULL;
			else
				it= &(sk->items[cur]);
			if (down)
				{
				n->parent=it;
				if (it != NULL)
					{
					it->child=n;
					if (!indef)
						{
						end=it->data+it->len;
						if (end < it->data)
							{
							ret=BER_ERR_TOO_LONG;
							goto done;
							}
						}
					indef=it->type & BER_TYPE_INDEFINITE;
					}
				else
					indef=0;
				n->next=NULL;
				}
			else
				{
				n->parent=it->parent;
				n->next=NULL;
				it->next=n;
				}
			it=n;
			down=0;
			cur=index;
			if ((it->tag == 0) && (it->len == 0) &&
				!(it->type & BER_TYPE_CLASS))
				{
				if (indef)
					{
					ret=2;
					it->parent->len=p-it->parent->data;
					continue;
					}
				ret=BER_ERR_BAD_EOC;
				goto done;
				}
			if (cons && (ind || (it->len != 0)))
				{
				indef=ind;
				down=1;
				}
			else
				{
				p+=it->len;
				if (p < buf)
					{
					ret=BER_ERR_TOO_LONG;
					goto done;
					}
				}
			if (end < p)
				{
				ret=BER_ERR_TOO_SHORT;
				goto done;
				}
			ret=1;
			if (p == end) ret=2;
			if (ind && !cons)
				{
				ret=BER_ERR_LENGTH;
				goto done;
				}
			break;
		case 2:
			/* one level up */
			up=it->parent;
			down=0;
			cur+=up-it;
			it=up;
			if (it == NULL)
				{
				ret=0;
				if (used != NULL) *used=p-buf;
				goto done;
				}
			up=it->parent;
			if (up != NULL)
				{
				indef=up->type & BER_TYPE_INDEFINITE;
				if (indef)
					end=all;
				else
					{
					end=up->data+up->len;
					if (end < up->data)
						{
						ret=BER_ERR_TOO_LONG;
						goto done;
						}
					}
				}
			else
				{
				end=all;
				indef=0;
				}
			if (end < p)
				{
				ret=BER_ERR_TOO_SHORT;
				goto done;
				}
			ret=1;
			if (end == p) ret=2;
			break;
			}
		}
done:
	return(ret);
	}

static unsigned char long_zero=0;

int BER_ITEM_set_long(BER_ITEM *it, long v, unsigned char *buf)
	{
	int i,n,neg,flags;
	unsigned int u;
	unsigned char *p;

	it->flags&= ~BER_FLAG_PREFIX;
	if (v == 0)
		{
		BER_ITEM_set_all(it,0,V_ASN1_INTEGER,&long_zero,1,0,0);
		return(0);
		}
	if (v < 0)
		{
		neg=1;
		u= -v;
		}
	else
		{
		neg=0;
		u=v;
		}
	flags=0;
	if (buf == NULL)
		{
		if ((buf=(unsigned char *)Malloc(8)) == NULL)
			return(BER_ERR_TOO_SHORT);
		flags=BER_FLAG_MALLOCED;
		}
	memset(buf,0,8);
	n=1;
	p= &(buf[6]);
	buf[6]=u;
	while (u >= 0x80)
		{
		u>>=8;
		p--;
		n++;
		*p=u;
		}
	for (i=0; i<n; i++)
		buf[i]=p[i];
	if (neg) buf[0]|=0x80;
	BER_ITEM_set_all(it,0,V_ASN1_INTEGER,buf,n,0,flags);
	return(0);
	}
