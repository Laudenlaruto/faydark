/* Faydark: RSA's, written from retail's code. SSLeay has none of it. */
#include <stdio.h>
#include "cryptlib.h"
#include "x509.h"
#include "sslcert.h"

#define SSLCERTerr(f,r)	ERR_PUT_error(26,(f),(r),ERR_file_name,__LINE__)

static struct
	{
	int flag0;
	int flag1;
	int (*new)();
	int (*free)();
	int (*verify)();
	int (*digest)();
	int (*to_binary)();
	int (*from_binary)();
	int (*reference_inc)();
	int (*get_signature_type)();
	int (*subject_name_cmp)();
	int (*get_issuer_name)();
	int (*get_subject_name)();
	int (*get_pubkey)();
	int (*get_serial_item)();
	int (*get_notAfter_item)();
	int (*get_notBefore_item)();
	int (*name_new)();
	int (*name_free)();
	int (*name_dup)();
	int (*name_hash)();
	int (*name_cmp)();
	int (*name_from_binary)();
	int (*name_to_binary)();
	int (*name_get_item)();
	int (*name_get_entry_count)();
	int (*name_get_entry)();
	int (*name_entry_get_items)();
	int (*store_get_by_subject)();
	int (*store_new)();
	int (*store_free)();
	int (*store_load_locations)();
	int (*store_set_default_paths)();
	int (*store_set_verify_cb)();
	int (*ctx_new)();
	int (*ctx_init)();
	int (*ctx_free)();
	int (*ctx_cleanup)();
	int (*ctx_get_ex_new_index)();
	int (*ctx_cleanup_ex_data)();
	int (*ctx_set_ex_data)();
	int (*ctx_get_ex_data)();
	int (*ctx_get_error)();
	int (*ctx_set_error)();
	int (*ctx_get_error_depth)();
	int (*ctx_get_current_cert)();
	int (*ctx_unknownB8)();
	int (*do_application_cb)();
	int (*do_verify_cb)();
	int (*check_private_key)();
	int (*pem_read_bio)();
	int (*from_binary_bio)();
	int (*pkey_new)();
	int (*pkey_free)();
	int (*pkey_from_binary)();
	int (*pkey_from_pubkey_binary)();
	int (*pkey_reference_inc)();
	int (*get_version)();
	} sslcert;

void sslcert_set_clear()
	{
	memset(&sslcert,0,sizeof(sslcert));
	}

int SSLCERT_set_flag(int flag, int value)
	{
	int ret=1;

	switch (flag)
		{
	case 0:
		sslcert.flag0=value;
		break;
	case 1:
		sslcert.flag1=value;
		break;
	default:
		ret=0;
		break;
		}
	return(ret);
	}

int SSLCERT_set_field(int field, SSLCERT_FUNC func)
	{
	int ret=1;

	switch (field)
		{
	case SSLCERT_FIELD_NEW:
		sslcert.new=func;
		break;
	case SSLCERT_FIELD_FREE:
		sslcert.free=func;
		break;
	case SSLCERT_FIELD_VERIFY:
		sslcert.verify=func;
		break;
	case SSLCERT_FIELD_DIGEST:
		sslcert.digest=func;
		break;
	case SSLCERT_FIELD_TO_BINARY:
		sslcert.to_binary=func;
		break;
	case SSLCERT_FIELD_FROM_BINARY:
		sslcert.from_binary=func;
		break;
	case SSLCERT_FIELD_REFERENCE_INC:
		sslcert.reference_inc=func;
		break;
	case SSLCERT_FIELD_GET_SIGNATURE_TYPE:
		sslcert.get_signature_type=func;
		break;
	case SSLCERT_FIELD_SUBJECT_NAME_CMP:
		sslcert.subject_name_cmp=func;
		break;
	case SSLCERT_FIELD_GET_ISSUER_NAME:
		sslcert.get_issuer_name=func;
		break;
	case SSLCERT_FIELD_GET_SUBJECT_NAME:
		sslcert.get_subject_name=func;
		break;
	case SSLCERT_FIELD_GET_PUBKEY:
		sslcert.get_pubkey=func;
		break;
	case SSLCERT_FIELD_GET_SERIAL_ITEM:
		sslcert.get_serial_item=func;
		break;
	case SSLCERT_FIELD_GET_NOTAFTER_ITEM:
		sslcert.get_notAfter_item=func;
		break;
	case SSLCERT_FIELD_GET_NOTBEFORE_ITEM:
		sslcert.get_notBefore_item=func;
		break;
	case SSLCERT_FIELD_NAME_NEW:
		sslcert.name_new=func;
		break;
	case SSLCERT_FIELD_NAME_FREE:
		sslcert.name_free=func;
		break;
	case SSLCERT_FIELD_NAME_DUP:
		sslcert.name_dup=func;
		break;
	case SSLCERT_FIELD_NAME_HASH:
		sslcert.name_hash=func;
		break;
	case SSLCERT_FIELD_NAME_CMP:
		sslcert.name_cmp=func;
		break;
	case SSLCERT_FIELD_NAME_FROM_BINARY:
		sslcert.name_from_binary=func;
		break;
	case SSLCERT_FIELD_NAME_TO_BINARY:
		sslcert.name_to_binary=func;
		break;
	case SSLCERT_FIELD_NAME_GET_ITEM:
		sslcert.name_get_item=func;
		break;
	case SSLCERT_FIELD_NAME_GET_ENTRY_COUNT:
		sslcert.name_get_entry_count=func;
		break;
	case SSLCERT_FIELD_NAME_GET_ENTRY:
		sslcert.name_get_entry=func;
		break;
	case SSLCERT_FIELD_NAME_ENTRY_GET_ITEMS:
		sslcert.name_entry_get_items=func;
		break;
	case SSLCERT_FIELD_STORE_NEW:
		sslcert.store_new=func;
		break;
	case SSLCERT_FIELD_STORE_FREE:
		sslcert.store_free=func;
		break;
	case SSLCERT_FIELD_STORE_LOAD_LOCATIONS:
		sslcert.store_load_locations=func;
		break;
	case SSLCERT_FIELD_STORE_SET_DEFAULT_PATHS:
		sslcert.store_set_default_paths=func;
		break;
	case SSLCERT_FIELD_STORE_SET_VERIFY_CB:
		sslcert.store_set_verify_cb=func;
		break;
	case SSLCERT_FIELD_STORE_GET_BY_SUBJECT:
		sslcert.store_get_by_subject=func;
		break;
	case SSLCERT_FIELD_CTX_NEW:
		sslcert.ctx_new=func;
		break;
	case SSLCERT_FIELD_CTX_INIT:
		sslcert.ctx_init=func;
		break;
	case SSLCERT_FIELD_CTX_FREE:
		sslcert.ctx_free=func;
		break;
	case SSLCERT_FIELD_CTX_CLEANUP:
		sslcert.ctx_cleanup=func;
		break;
	case SSLCERT_FIELD_CTX_GET_EX_NEW_INDEX:
		sslcert.ctx_get_ex_new_index=func;
		break;
	case SSLCERT_FIELD_CTX_CLEANUP_EX_DATA:
		sslcert.ctx_cleanup_ex_data=func;
		break;
	case SSLCERT_FIELD_CTX_SET_EX_DATA:
		sslcert.ctx_set_ex_data=func;
		break;
	case SSLCERT_FIELD_CTX_GET_EX_DATA:
		sslcert.ctx_get_ex_data=func;
		break;
	case SSLCERT_FIELD_CTX_GET_ERROR:
		sslcert.ctx_get_error=func;
		break;
	case SSLCERT_FIELD_CTX_SET_ERROR:
		sslcert.ctx_set_error=func;
		break;
	case SSLCERT_FIELD_CTX_GET_ERROR_DEPTH:
		sslcert.ctx_get_error_depth=func;
		break;
	case SSLCERT_FIELD_CTX_GET_CURRENT_CERT:
		sslcert.ctx_get_current_cert=func;
		break;
	case SSLCERT_FIELD_CTX_UNKNOWNB8:
		sslcert.ctx_unknownB8=func;
		break;
	case SSLCERT_FIELD_PEM_READ_BIO:
		sslcert.pem_read_bio=func;
		break;
	case SSLCERT_FIELD_CHECK_PRIVATE_KEY:
		sslcert.check_private_key=func;
		break;
	case SSLCERT_FIELD_FROM_BINARY_BIO:
		sslcert.from_binary_bio=func;
		break;
	case SSLCERT_FIELD_DO_APPLICATION_CB:
		sslcert.do_application_cb=func;
		break;
	case SSLCERT_FIELD_DO_VERIFY_CB:
		sslcert.do_verify_cb=func;
		break;
	case SSLCERT_FIELD_PKEY_NEW:
		sslcert.pkey_new=func;
		break;
	case SSLCERT_FIELD_PKEY_FREE:
		sslcert.pkey_free=func;
		break;
	case SSLCERT_FIELD_PKEY_FROM_BINARY:
		sslcert.pkey_from_binary=func;
		break;
	case SSLCERT_FIELD_PKEY_FROM_PUBKEY_BINARY:
		sslcert.pkey_from_pubkey_binary=func;
		break;
	case SSLCERT_FIELD_PKEY_REFERENCE_INC:
		sslcert.pkey_reference_inc=func;
		break;
	default:
		ret=0;
		break;
		}
	return(ret);
	}

int SSLCERT_get_flag(int flag)
	{
	int ret= -1;

	switch (flag)
		{
	case 0:
		ret=sslcert.flag0;
		break;
	case 1:
		ret=sslcert.flag1;
		break;
		}
	return(ret);
	}

X509 *SSLCERT_new()
	{
	if (sslcert.new == NULL)
		{
		SSLCERTerr(132,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509 *)sslcert.new());
	}

void SSLCERT_free(X509 *x)
	{
	if (sslcert.free == NULL)
		{
		SSLCERTerr(112,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.free(x);
	}

int SSLCERT_verify(X509 *x, EVP_PKEY *key)
	{
	if (sslcert.verify == NULL)
		{
		SSLCERTerr(150,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.verify(x,key));
	}

int SSLCERT_digest(X509 *x, EVP_MD *type, unsigned char *md, unsigned int *len)
	{
	if (sslcert.digest == NULL)
		{
		SSLCERTerr(110,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.digest(x,type,md,len));
	}

int SSLCERT_to_binary(X509 *x, unsigned char **pp)
	{
	if (sslcert.to_binary == NULL)
		{
		SSLCERTerr(106,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.to_binary(x,pp));
	}

X509 *SSLCERT_from_binary(X509 **x, unsigned char **pp, long length)
	{
	if (sslcert.from_binary == NULL)
		{
		SSLCERTerr(105,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509 *)sslcert.from_binary(x,pp,length));
	}

void SSLCERT_reference_inc(X509 *x)
	{
	if (sslcert.reference_inc == NULL)
		{
		SSLCERTerr(136,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.reference_inc(x);
	}

int SSLCERT_get_signature_type(X509 *x)
	{
	if (sslcert.get_signature_type == NULL)
		{
		SSLCERTerr(119,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.get_signature_type(x));
	}

int SSLCERT_subject_name_cmp(X509 *a, X509 *b)
	{
	if (sslcert.subject_name_cmp == NULL)
		{
		SSLCERTerr(149,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.subject_name_cmp(a,b));
	}

X509_NAME *SSLCERT_get_issuer_name(X509 *x)
	{
	if (sslcert.get_issuer_name == NULL)
		{
		SSLCERTerr(114,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_NAME *)sslcert.get_issuer_name(x));
	}

X509_NAME *SSLCERT_get_subject_name(X509 *x)
	{
	if (sslcert.get_subject_name == NULL)
		{
		SSLCERTerr(120,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_NAME *)sslcert.get_subject_name(x));
	}

EVP_PKEY *SSLCERT_get_pubkey(X509 *x)
	{
	if (sslcert.get_pubkey == NULL)
		{
		SSLCERTerr(117,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((EVP_PKEY *)sslcert.get_pubkey(x));
	}

int SSLCERT_get_serialNumber_info(X509 *x, int *type, unsigned char **data, long *length)
	{
	SSLCERT_ITEM item;
	int ret;

	if (sslcert.get_serial_item == NULL)
		{
		SSLCERTerr(118,SSLCERT_R_NOT_SET);
		return(0);
		}
	ret=sslcert.get_serial_item(x,&item);
	if (ret)
		{
		*type=item.type;
		*data=item.data;
		*length=item.length;
		}
	return(ret);
	}

int SSLCERT_get_notAfter(X509 *x, int *type, unsigned char **data, long *length)
	{
	SSLCERT_ITEM item;
	int ret;

	if (sslcert.get_notAfter_item == NULL)
		{
		SSLCERTerr(115,SSLCERT_R_NOT_SET);
		return(0);
		}
	ret=sslcert.get_notAfter_item(x,&item);
	if (ret == 1)
		{
		*type=item.type;
		*data=item.data;
		*length=item.length;
		}
	return(ret);
	}

int SSLCERT_get_notBefore(X509 *x, int *type, unsigned char **data, long *length)
	{
	SSLCERT_ITEM item;
	int ret;

	if (sslcert.get_notBefore_item == NULL)
		{
		SSLCERTerr(116,SSLCERT_R_NOT_SET);
		return(0);
		}
	ret=sslcert.get_notBefore_item(x,&item);
	if (ret == 1)
		{
		*type=item.type;
		*data=item.data;
		*length=item.length;
		}
	return(ret);
	}

X509_NAME *SSLCERT_NAME_new()
	{
	if (sslcert.name_new == NULL)
		{
		SSLCERTerr(130,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_NAME *)sslcert.name_new());
	}

void SSLCERT_NAME_free(X509_NAME *name)
	{
	if (sslcert.name_free == NULL)
		{
		SSLCERTerr(124,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.name_free(name);
	}

X509_NAME *SSLCERT_NAME_dup(X509_NAME *name)
	{
	if (sslcert.name_dup == NULL)
		{
		SSLCERTerr(122,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_NAME *)sslcert.name_dup(name));
	}

unsigned long SSLCERT_NAME_hash(X509_NAME *name)
	{
	if (sslcert.name_hash == NULL)
		{
		SSLCERTerr(129,SSLCERT_R_NOT_SET);
		return(0);
		}
	return((unsigned long)sslcert.name_hash(name));
	}

int SSLCERT_NAME_cmp(X509_NAME *a, X509_NAME *b)
	{
	if (sslcert.name_cmp == NULL)
		{
		SSLCERTerr(121,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.name_cmp(a,b));
	}

X509_NAME *SSLCERT_NAME_from_binary(X509_NAME **name, unsigned char **pp, long length)
	{
	if (sslcert.name_from_binary == NULL)
		{
		SSLCERTerr(125,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_NAME *)sslcert.name_from_binary(name,pp,length));
	}

int SSLCERT_NAME_to_binary(X509_NAME *name, unsigned char **pp)
	{
	if (sslcert.name_to_binary == NULL)
		{
		SSLCERTerr(131,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.name_to_binary(name,pp));
	}

int SSLCERT_NAME_get_info(X509_NAME *name, unsigned char **data, long *length)
	{
	SSLCERT_ITEM item;
	int ret;

	if (sslcert.name_get_item == NULL)
		{
		SSLCERTerr(128,SSLCERT_R_NOT_SET);
		return(0);
		}
	ret=sslcert.name_get_item(name,&item);
	if (ret == 1)
		{
		*data=item.data;
		*length=item.length;
		}
	return(ret);
	}

int SSLCERT_NAME_get_entry_count(X509_NAME *name)
	{
	if (sslcert.name_get_entry_count == NULL)
		{
		SSLCERTerr(127,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.name_get_entry_count(name));
	}

X509_NAME_ENTRY *SSLCERT_NAME_get_entry(X509_NAME *name, int loc)
	{
	if (sslcert.name_get_entry == NULL)
		{
		SSLCERTerr(126,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_NAME_ENTRY *)sslcert.name_get_entry(name,loc));
	}

int SSLCERT_NAME_ENTRY_get_info(X509_NAME_ENTRY *ne, int *oid_type, unsigned char **oid, long *oid_length,
	int *type, unsigned char **data, long *length)
	{
	SSLCERT_ITEM o,d;
	int ret;

	if (sslcert.name_entry_get_items == NULL)
		{
		SSLCERTerr(123,SSLCERT_R_NOT_SET);
		return(0);
		}
	ret=sslcert.name_entry_get_items(ne,&o,&d);
	if (ret == 1)
		{
		if (oid_type != NULL) *oid_type=o.type;
		if (oid != NULL) *oid=o.data;
		if (oid_length != NULL) *oid_length=o.length;
		if (type != NULL) *type=d.type;
		if (data != NULL) *data=d.data;
		if (length != NULL) *length=d.length;
		}
	return(ret);
	}

int SSLCERT_NAME_ENTRY_get_oid_info(X509_NAME_ENTRY *ne, int *type, unsigned char **data, long *length)
	{
	return(SSLCERT_NAME_ENTRY_get_info(ne,type,data,length,NULL,NULL,NULL));
	}

int SSLCERT_NAME_ENTRY_get_data_info(X509_NAME_ENTRY *ne, int *type, unsigned char **data, long *length)
	{
	return(SSLCERT_NAME_ENTRY_get_info(ne,NULL,NULL,NULL,type,data,length));
	}

X509_STORE *SSLCERT_STORE_new()
	{
	if (sslcert.store_new == NULL)
		{
		SSLCERTerr(148,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_STORE *)sslcert.store_new());
	}

void SSLCERT_STORE_free(X509_STORE *store)
	{
	if (sslcert.store_free == NULL)
		{
		SSLCERTerr(146,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.store_free(store);
	}

int SSLCERT_STORE_load_locations(X509_STORE *store, char *file, char *path)
	{
	if (sslcert.store_load_locations == NULL)
		{
		SSLCERTerr(103,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.store_load_locations(store,file,path));
	}

int SSLCERT_STORE_set_default_paths(X509_STORE *store)
	{
	if (sslcert.store_set_default_paths == NULL)
		{
		SSLCERTerr(104,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.store_set_default_paths(store));
	}

int SSLCERT_STORE_set_verify_cb(X509_STORE *store, int (*cb)())
	{
	if (sslcert.store_set_verify_cb == NULL)
		return(0);
	return(sslcert.store_set_verify_cb(store,cb));
	}

int SSLCERT_STORE_get_by_subject(X509_STORE_CTX *ctx, int type, X509_NAME *name, X509_OBJECT *ret)
	{
	if (sslcert.store_get_by_subject == NULL)
		{
		SSLCERTerr(147,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.store_get_by_subject(ctx,type,name,ret));
	}

X509_STORE_CTX *SSLCERT_STORE_CTX_new()
	{
	if (sslcert.ctx_new == NULL)
		{
		SSLCERTerr(153,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509_STORE_CTX *)sslcert.ctx_new());
	}

void SSLCERT_STORE_CTX_init(X509_STORE_CTX *ctx, X509_STORE *store, X509 *x, STACK *chain)
	{
	if (sslcert.ctx_init == NULL)
		{
		SSLCERTerr(143,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.ctx_init(ctx,store,x,chain);
	}

void SSLCERT_STORE_CTX_free(X509_STORE_CTX *ctx)
	{
	if (sslcert.ctx_free == NULL)
		{
		SSLCERTerr(152,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.ctx_free(ctx);
	}

void SSLCERT_STORE_CTX_cleanup(X509_STORE_CTX *ctx)
	{
	if (sslcert.ctx_cleanup == NULL)
		{
		SSLCERTerr(137,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.ctx_cleanup(ctx);
	}

int SSLCERT_STORE_CTX_get_ex_new_index(long argl, char *argp, int (*new_func)(), int (*dup_func)(), void (*free_func)())
	{
	if (sslcert.ctx_get_ex_new_index == NULL)
		{
		SSLCERTerr(102,SSLCERT_R_NOT_SET);
		return(-1);
		}
	return(sslcert.ctx_get_ex_new_index(argl,argp,new_func,dup_func,free_func));
	}

int SSLCERT_STORE_CTX_cleanup_ex_data()
	{
	if (sslcert.ctx_cleanup_ex_data == NULL)
		{
		SSLCERTerr(138,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.ctx_cleanup_ex_data());
	}

int SSLCERT_STORE_CTX_set_ex_data(X509_STORE_CTX *ctx, int idx, char *data)
	{
	if (sslcert.ctx_set_ex_data == NULL)
		{
		SSLCERTerr(145,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.ctx_set_ex_data(ctx,idx,data));
	}

char *SSLCERT_STORE_CTX_get_ex_data(X509_STORE_CTX *ctx, int idx)
	{
	if (sslcert.ctx_get_ex_data == NULL)
		{
		SSLCERTerr(142,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((char *)sslcert.ctx_get_ex_data(ctx,idx));
	}

int SSLCERT_STORE_CTX_get_error(X509_STORE_CTX *ctx)
	{
	if (sslcert.ctx_get_error == NULL)
		{
		SSLCERTerr(140,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.ctx_get_error(ctx));
	}

void SSLCERT_STORE_CTX_set_error(X509_STORE_CTX *ctx, int error)
	{
	if (sslcert.ctx_set_error == NULL)
		{
		SSLCERTerr(144,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.ctx_set_error(ctx,error);
	}

int SSLCERT_STORE_CTX_get_error_depth(X509_STORE_CTX *ctx)
	{
	if (sslcert.ctx_get_error_depth == NULL)
		{
		SSLCERTerr(141,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.ctx_get_error_depth(ctx));
	}

X509 *SSLCERT_STORE_CTX_get_current_cert(X509_STORE_CTX *ctx)
	{
	if (sslcert.ctx_get_current_cert == NULL)
		{
		SSLCERTerr(139,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509 *)sslcert.ctx_get_current_cert(ctx));
	}

int SSLCERT_do_application_cb(int (*cb)(), X509 **chain, char *arg)
	{
	if (sslcert.do_application_cb == NULL)
		{
		SSLCERTerr(111,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.do_application_cb(cb,chain,arg));
	}

int SSLCERT_do_verify_cb(char *s, X509 **chain, X509_STORE *store, int (*app_cb)(), char *app_arg, long *error)
	{
	if (sslcert.do_verify_cb == NULL)
		{
		SSLCERTerr(100,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.do_verify_cb(s,chain,store,app_cb,app_arg,error));
	}

int SSLCERT_check_private_key(X509 *x, EVP_PKEY *key)
	{
	if (sslcert.check_private_key == NULL)
		{
		SSLCERTerr(109,SSLCERT_R_NOT_SET);
		return(0);
		}
	return(sslcert.check_private_key(x,key));
	}

X509 *SSLCERT_PEM_read_bio_SSLCERT(BIO *bp, X509 **x, int (*cb)())
	{
	if (sslcert.pem_read_bio == NULL)
		{
		SSLCERTerr(133,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509 *)sslcert.pem_read_bio(bp,x,cb));
	}

X509 *SSLCERT_from_binary_bio(BIO *bp, X509 **x)
	{
	if (sslcert.from_binary_bio == NULL)
		{
		SSLCERTerr(113,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((X509 *)sslcert.from_binary_bio(bp,x));
	}

EVP_PKEY *SSLCERT_PKEY_new()
	{
	if (sslcert.pkey_new == NULL)
		{
		SSLCERTerr(135,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((EVP_PKEY *)sslcert.pkey_new());
	}

void SSLCERT_PKEY_free(EVP_PKEY *key)
	{
	if (sslcert.pkey_free == NULL)
		{
		SSLCERTerr(134,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.pkey_free(key);
	}

EVP_PKEY *SSLCERT_PKEY_from_binary(int type, EVP_PKEY **key, unsigned char **pp, long length)
	{
	if (sslcert.pkey_from_binary == NULL)
		{
		SSLCERTerr(107,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((EVP_PKEY *)sslcert.pkey_from_binary(type,key,pp,length));
	}

EVP_PKEY *SSLCERT_PKEY_from_PUBKEY_binary(int type, EVP_PKEY **key, unsigned char **pp, long length)
	{
	if (sslcert.pkey_from_pubkey_binary == NULL)
		{
		SSLCERTerr(108,SSLCERT_R_NOT_SET);
		return(NULL);
		}
	return((EVP_PKEY *)sslcert.pkey_from_pubkey_binary(type,key,pp,length));
	}

void SSLCERT_PKEY_reference_inc(EVP_PKEY *key)
	{
	if (sslcert.pkey_reference_inc == NULL)
		{
		SSLCERTerr(136,SSLCERT_R_NOT_SET);
		return;
		}
	sslcert.pkey_reference_inc(key);
	}

long SSLCERT_get_version(X509 *x)
	{
	if (sslcert.get_version == NULL)
		{
		SSLCERTerr(151,SSLCERT_R_NOT_SET);
		return(0);
		}
	return((long)sslcert.get_version(x));
	}

char *SSLCERT_OID_to_string(unsigned char *oid, int len, int short_name)
	{
	if ((len != 3) || (oid[0] != 0x55) || (oid[1] != 0x04))
		return(NULL);
	switch (oid[2])
		{
	case 3:
		if (!short_name)
			return("commonName");
		else
			return("CN");
	case 4:
		if (!short_name)
			return("surname");
		else
			return("S");
	case 5:
		if (!short_name)
			return("serialNumber");
		else
			return("SN");
	case 6:
		if (!short_name)
			return("countryName");
		else
			return("C");
	case 7:
		if (!short_name)
			return("localityName");
		else
			return("L");
	case 8:
		if (!short_name)
			return("stateOrProvinceName");
		else
			return("ST");
	case 10:
		if (!short_name)
			return("organizationName");
		else
			return("O");
	case 11:
		if (!short_name)
			return("organizationalUnitName");
		else
			return("OU");
	case 12:
		if (!short_name)
			return("title");
		else
			return("T");
	case 13:
		if (!short_name)
			return("description");
		else
			return("D");
	case 42:
		if (!short_name)
			return("givenName");
		else
			return("G");
	case 43:
		if (!short_name)
			return("initials");
		else
			return("I");
	case 45:
		if (!short_name)
			return("uniqueIdentifier");
		else
			return("UID");
		}
	return(NULL);
	}
