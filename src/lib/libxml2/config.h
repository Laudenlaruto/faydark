/* Faydark: written by hand for the game build (no configure run); see README.md */
#define STDC_HEADERS 1
#define HAVE_CTYPE_H 1
#define HAVE_STDARG_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_MATH_H 1
#define HAVE_ERRNO_H 1
#define HAVE_UNISTD_H 1
#define HAVE_ISNAN 1
#define HAVE_FPRINTF 1
#define HAVE_PRINTF 1
#define HAVE_SPRINTF 1
#define HAVE_SSCANF 1
#define HAVE_VFPRINTF 1
#define HAVE_VSPRINTF 1
#define PACKAGE "libxml2"
#define VERSION "2.3.6"
/* the game has no snprintf: its libxml calls vsprintf without the size (error.c, xpath.c...) */
#define snprintf(buf, size, fmt...) sprintf(buf, fmt)
#define vsnprintf(buf, size, fmt, ap) vsprintf(buf, fmt, ap)
