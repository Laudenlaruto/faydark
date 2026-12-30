/* Faydark: RSA's, written from retail's code. SSLeay has none of it. The table of sslcert.c, filled with the library's own functions. */
#include <stdio.h>
#include "cryptlib.h"
#include "x509.h"
#include "pem.h"
#include "ssl.h"
#include "sslcert.h"

static int x509_get_serial_item(X509 *x, SSLCERT_ITEM *item)
	{
	ASN1_STRING *s;
	int ret=0;

	s=X509_get_serialNumber(x);
	if ((s != NULL) && (item != NULL))
		{
		ret=1;
		item->length=s->length;
		item->data=s->data;
		item->type=s->type;
		}
	return(ret);
	}

/* the application checks the certificates itself: it gets the list and its length, its own argument and the place of the result */
static int x509_do_application_cb(SSL *s, STACK *chain, int (*cb)(), char *arg, long *error)
	{
	int ret=0;

	if (cb != NULL)
		ret=cb(s,(X509 **)chain->data,sk_num(chain),arg,error);
	return(ret);
	}

static int x509_do_verify_cb(SSL *s, STACK *chain, X509_STORE *store, int (*app_cb)(), char *app_arg, long *error)
	{
	X509_STORE_CTX ctx;
	int ret;

	X509_STORE_CTX_init(&ctx,store,(X509 *)sk_value(chain,0),chain);
	if (SSL_get_verify_depth(s) >= 0)
		X509_STORE_CTX_set_depth(&ctx,SSL_get_verify_depth(s));
	X509_STORE_CTX_set_ex_data(&ctx,SSL_get_ex_data_X509_STORE_CTX_idx(),(char *)s);
	if (app_cb != NULL)
		ret=app_cb(&ctx,app_arg);
	else
		ret=X509_verify_cert(&ctx,app_arg);
	if (error != NULL)
		*error=ctx.error;
	X509_STORE_CTX_cleanup(&ctx);
	return(ret);
	}

static int x509_get_notAfter_item(X509 *x, SSLCERT_ITEM *item)
	{
	ASN1_STRING *s;
	int ret=0;

	s=X509_get_notAfter(x);
	if ((s != NULL) && (item != NULL))
		{
		ret=1;
		item->length=s->length;
		item->data=s->data;
		item->type=s->type;
		}
	return(ret);
	}

static int x509_get_notBefore_item(X509 *x, SSLCERT_ITEM *item)
	{
	ASN1_STRING *s;
	int ret=0;

	s=X509_get_notBefore(x);
	if ((s != NULL) && (item != NULL))
		{
		ret=1;
		item->length=s->length;
		item->data=s->data;
		item->type=s->type;
		}
	return(ret);
	}

static int x509_name_get_item(X509_NAME *name, SSLCERT_ITEM *item)
	{
	int ret=0;

	if ((i2d_X509_NAME(name,NULL) > 0) && (item != NULL) && (name->bytes != NULL))
		{
		ret=1;
		item->length=name->bytes->length;
		item->data=(unsigned char *)name->bytes->data;
		item->type=45;
		}
	return(ret);
	}

static int x509_name_entry_get_items(X509_NAME_ENTRY *ne, SSLCERT_ITEM *oid, SSLCERT_ITEM *data)
	{
	int ret=0;

	if (oid != NULL)
		{
		ret=1;
		oid->type=V_ASN1_OBJECT;
		oid->data=ne->object->data;
		oid->length=ne->object->length;
		}
	if (data != NULL)
		{
		ret=1;
		data->type=ne->value->type;
		data->data=ne->value->data;
		data->length=ne->value->length;
		}
	return(ret);
	}

static int x509_store_set_verify_cb(X509_STORE *store, int (*cb)())
	{
	store->verify_cb=cb;
	return(1);
	}

static EVP_PKEY *x509_pkey_from_pubkey_binary(int type, EVP_PKEY **key, unsigned char **pp, long length)
	{
	X509_PUBKEY *pk;
	EVP_PKEY *ret;

	pk=d2i_X509_PUBKEY(NULL,pp,length);
	if (pk == NULL) return(NULL);
	ret=X509_PUBKEY_get(pk);
	if ((key != NULL) && (ret != NULL))
		{
		if (*key != NULL) SSLCERT_PKEY_free(*key);
		*key=ret;
		SSLCERT_PKEY_reference_inc(ret);
		}
	X509_PUBKEY_free(pk);
	return(ret);
	}

int SSLCERT_normal_setup()
	{
	sslcert_set_clear();
	SSLCERT_set_flag(0,1);
	SSLCERT_set_flag(1,1);
	SSLCERT_set_field(SSLCERT_FIELD_NEW,(SSLCERT_FUNC)X509_new);
	SSLCERT_set_field(SSLCERT_FIELD_FREE,(SSLCERT_FUNC)X509_free);
	SSLCERT_set_field(SSLCERT_FIELD_VERIFY,(SSLCERT_FUNC)X509_verify);
	SSLCERT_set_field(SSLCERT_FIELD_DIGEST,(SSLCERT_FUNC)X509_digest);
	SSLCERT_set_field(SSLCERT_FIELD_TO_BINARY,(SSLCERT_FUNC)i2d_X509);
	SSLCERT_set_field(SSLCERT_FIELD_FROM_BINARY,(SSLCERT_FUNC)d2i_X509);
	SSLCERT_set_field(SSLCERT_FIELD_REFERENCE_INC,(SSLCERT_FUNC)X509_reference_inc);
	SSLCERT_set_field(SSLCERT_FIELD_GET_SIGNATURE_TYPE,(SSLCERT_FUNC)X509_get_signature_type);
	SSLCERT_set_field(SSLCERT_FIELD_SUBJECT_NAME_CMP,(SSLCERT_FUNC)X509_subject_name_cmp);
	SSLCERT_set_field(SSLCERT_FIELD_GET_ISSUER_NAME,(SSLCERT_FUNC)X509_get_issuer_name);
	SSLCERT_set_field(SSLCERT_FIELD_GET_SUBJECT_NAME,(SSLCERT_FUNC)X509_get_subject_name);
	SSLCERT_set_field(SSLCERT_FIELD_GET_PUBKEY,(SSLCERT_FUNC)X509_get_pubkey);
	SSLCERT_set_field(SSLCERT_FIELD_GET_SERIAL_ITEM,(SSLCERT_FUNC)x509_get_serial_item);
	SSLCERT_set_field(SSLCERT_FIELD_GET_NOTAFTER_ITEM,(SSLCERT_FUNC)x509_get_notAfter_item);
	SSLCERT_set_field(SSLCERT_FIELD_GET_NOTBEFORE_ITEM,(SSLCERT_FUNC)x509_get_notBefore_item);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_NEW,(SSLCERT_FUNC)X509_NAME_new);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_FREE,(SSLCERT_FUNC)X509_NAME_free);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_DUP,(SSLCERT_FUNC)X509_NAME_dup);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_HASH,(SSLCERT_FUNC)X509_NAME_hash);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_CMP,(SSLCERT_FUNC)X509_NAME_cmp);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_FROM_BINARY,(SSLCERT_FUNC)d2i_X509_NAME);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_TO_BINARY,(SSLCERT_FUNC)i2d_X509_NAME);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_GET_ITEM,(SSLCERT_FUNC)x509_name_get_item);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_GET_ENTRY_COUNT,(SSLCERT_FUNC)X509_NAME_get_entry_count);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_GET_ENTRY,(SSLCERT_FUNC)X509_NAME_get_entry);
	SSLCERT_set_field(SSLCERT_FIELD_NAME_ENTRY_GET_ITEMS,(SSLCERT_FUNC)x509_name_entry_get_items);
	SSLCERT_set_field(SSLCERT_FIELD_STORE_GET_BY_SUBJECT,(SSLCERT_FUNC)X509_STORE_get_by_subject);
	SSLCERT_set_field(SSLCERT_FIELD_DO_APPLICATION_CB,(SSLCERT_FUNC)x509_do_application_cb);
	SSLCERT_set_field(SSLCERT_FIELD_DO_VERIFY_CB,(SSLCERT_FUNC)x509_do_verify_cb);
	SSLCERT_set_field(SSLCERT_FIELD_CHECK_PRIVATE_KEY,(SSLCERT_FUNC)X509_check_private_key);
	SSLCERT_set_field(SSLCERT_FIELD_PEM_READ_BIO,(SSLCERT_FUNC)PEM_read_bio_X509);
	SSLCERT_set_field(SSLCERT_FIELD_FROM_BINARY_BIO,(SSLCERT_FUNC)d2i_X509_bio);
	SSLCERT_set_field(SSLCERT_FIELD_STORE_NEW,(SSLCERT_FUNC)X509_STORE_new);
	SSLCERT_set_field(SSLCERT_FIELD_STORE_FREE,(SSLCERT_FUNC)X509_STORE_free);
	SSLCERT_set_field(SSLCERT_FIELD_STORE_LOAD_LOCATIONS,(SSLCERT_FUNC)X509_STORE_load_locations);
	SSLCERT_set_field(SSLCERT_FIELD_STORE_SET_DEFAULT_PATHS,(SSLCERT_FUNC)X509_STORE_set_default_paths);
	SSLCERT_set_field(SSLCERT_FIELD_STORE_SET_VERIFY_CB,(SSLCERT_FUNC)x509_store_set_verify_cb);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_NEW,(SSLCERT_FUNC)X509_STORE_CTX_new);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_INIT,(SSLCERT_FUNC)X509_STORE_CTX_init);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_FREE,(SSLCERT_FUNC)X509_STORE_CTX_free);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_CLEANUP,(SSLCERT_FUNC)X509_STORE_CTX_cleanup);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_GET_EX_NEW_INDEX,(SSLCERT_FUNC)X509_STORE_CTX_get_ex_new_index);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_CLEANUP_EX_DATA,(SSLCERT_FUNC)X509_STORE_CTX_cleanup_ex_data);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_SET_EX_DATA,(SSLCERT_FUNC)X509_STORE_CTX_set_ex_data);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_GET_EX_DATA,(SSLCERT_FUNC)X509_STORE_CTX_get_ex_data);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_GET_ERROR,(SSLCERT_FUNC)X509_STORE_CTX_get_error);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_SET_ERROR,(SSLCERT_FUNC)X509_STORE_CTX_set_error);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_GET_ERROR_DEPTH,(SSLCERT_FUNC)X509_STORE_CTX_get_error_depth);
	SSLCERT_set_field(SSLCERT_FIELD_CTX_GET_CURRENT_CERT,(SSLCERT_FUNC)X509_STORE_CTX_get_current_cert);
	SSLCERT_set_field(SSLCERT_FIELD_PKEY_FROM_BINARY,(SSLCERT_FUNC)d2i_PrivateKey);
	SSLCERT_set_field(SSLCERT_FIELD_PKEY_NEW,(SSLCERT_FUNC)SSL_EVP_PKEY_new);
	SSLCERT_set_field(SSLCERT_FIELD_PKEY_FREE,(SSLCERT_FUNC)SSL_EVP_PKEY_free);
	SSLCERT_set_field(SSLCERT_FIELD_PKEY_FROM_PUBKEY_BINARY,(SSLCERT_FUNC)x509_pkey_from_pubkey_binary);
	SSLCERT_set_field(SSLCERT_FIELD_PKEY_REFERENCE_INC,(SSLCERT_FUNC)SSL_EVP_PKEY_reference_inc);
	SSLCERT_set_field(56,(SSLCERT_FUNC)X509_get_version);
	return(1);
	}
