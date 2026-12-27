/* ---- BASE64 Routines ---- */
#ifdef BASE64
extern int base64_encode(const unsigned char *in,  unsigned int len, 
                               unsigned char *out, unsigned int *outlen);

extern int base64_decode(const unsigned char *in,  unsigned int len, 
                               unsigned char *out, unsigned int *outlen);
#endif

/* ---- MEM routines ---- */
extern void zeromem(void *dst, unsigned int len);
extern void burn_stack(unsigned int len);

extern const char *error_to_string(int errno);

extern const char *crypt_build_settings;
