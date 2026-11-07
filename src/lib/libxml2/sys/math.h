#ifndef _MATH_H_
#define _MATH_H_
double floor(double);
double ceil(double);
double pow(double, double);
double log10(double);
double fmod(double, double);
double fabs(double);
int isnan(double);
#define isinf(x) 0     /* retail xmlXPathFormatNumber has no isinf call and no Infinity cases */
#endif
