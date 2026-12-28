/* This file does not see the prototypes of the T_ functions: retail keeps a value out of v0 after calls of T_memset, T_memcpy and
   T_memmove here, as after calls of functions that return int. The other files have them as void. */
#define T_FUNCTIONS_UNDECLARED
#include "asn.h"

/* UTCTime, as seconds since 1970, and GeneralizedTime, as a structure */

typedef struct {
  UINT2 year;
  UINT2 month;
  UINT2 day;
  UINT2 hour;
  UINT2 minute;
  UINT2 second;
  UINT4 microsecond;
  short zone;                           /* minutes east of Greenwich */
} ASN_TIME;

#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')
#define TWO_DIGITS(p) (((p)[0] - '0') * 10 + ((p)[1] - '0'))

#define DAY 86400
#define YEAR_LENGTH(year) (((year) & 3) ? 365 * DAY : 366 * DAY)
#define MONTH_DAYS(year, month) ((((year) & 3) == 0 && (month) == 2) ? 29 : DAYS_IN_MONTH[(month) - 1])

static int DAYS_IN_MONTH[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

static int EncodeUTC(unsigned char *, unsigned int *, UINT4);
static int DecodeUTC(UINT4 *, unsigned char *, unsigned int);
static int EncodeGeneralized(unsigned char *, unsigned int *, ASN_TIME *);
static int DecodeGeneralized(ASN_TIME *, unsigned char *, unsigned int);
static int ToGreenwich(ASN_TIME *);
static int DecodeFraction(ASN_TIME *, unsigned char *, unsigned int, unsigned int *, unsigned int);

int BERDecodeUTCTime(ASN_DECODE_CTX *context, UINT4 *value)
{
  return (DecodeUTC(value, context->contents.data, context->contents.len));
}

int DEREncodeUTCTime(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, UINT4 *value)
{
  int status;
  unsigned char string[32];
  unsigned int len;

  if (value == NULL)
    return (0);
  if ((status = EncodeUTC(string, &len, *value)) != 0)
    return (status);
  return (ASN_AddElement(context, tag, level, string, len));
}

static int EncodeUTC(unsigned char *string, unsigned int *len, UINT4 time)
{
  int year, month, day, hour, minute;
  UINT4 length;

  for (year = 70; time >= (length = YEAR_LENGTH(year)); year++)
    time -= length;
  if (year >= 170)
    return (ASN_ERR_ARGUMENT);
  for (month = 1; time >= (length = MONTH_DAYS(year, month) * DAY); month++)
    time -= length;
  if (year >= 100)
    year -= 100;
  day = time / DAY + 1;
  time -= (day - 1) * DAY;
  hour = time / 3600;
  time -= hour * 3600;
  minute = time / 60;
  time -= minute * 60;
  string[0] = year / 10 + '0';
  string[1] = year % 10 + '0';
  string[2] = month / 10 + '0';
  string[3] = month % 10 + '0';
  string[4] = day / 10 + '0';
  string[5] = day % 10 + '0';
  string[6] = hour / 10 + '0';
  string[7] = hour % 10 + '0';
  string[8] = minute / 10 + '0';
  string[9] = minute % 10 + '0';
  string[10] = (int)time / 10 + '0';
  string[11] = (int)time % 10 + '0';
  string[12] = 'Z';
  *len = 13;
  return (0);
}

static int DecodeUTC(UINT4 *time, unsigned char *string, unsigned int len)
{
  int year, month, day, hour, minute, second, zoneHour, zoneMinute;
  unsigned int i;
  char sign;

  zoneMinute = 0;
  zoneHour = 0;
  if (!IS_DIGIT(string[0]) || !IS_DIGIT(string[1]) || !IS_DIGIT(string[2]) || !IS_DIGIT(string[3]) || !IS_DIGIT(string[4]) ||
    !IS_DIGIT(string[5]) || !IS_DIGIT(string[6]) || !IS_DIGIT(string[7]) || !IS_DIGIT(string[8]) || !IS_DIGIT(string[9]))
    return (ASN_ERR_ENCODING);
  year = TWO_DIGITS(string);
  month = TWO_DIGITS(string + 2);
  day = TWO_DIGITS(string + 4);
  hour = TWO_DIGITS(string + 6);
  minute = TWO_DIGITS(string + 8);
  if (IS_DIGIT(string[10])) {
    if (!IS_DIGIT(string[11]))
      return (ASN_ERR_ENCODING);
    second = TWO_DIGITS(string + 10);
    i = 12;
  }
  else {
    second = 0;
    i = 10;
  }
  if (year < 0 || year > 99 || month < 1 || month > 12 || day < 1 || day > MONTH_DAYS(year, month) || hour < 0 || hour > 23 ||
    minute < 0 || minute > 59 || second < 0 || second > 59)
    return (ASN_ERR_ENCODING);
  sign = string[i++];
  if (sign == '+' || sign == '-') {
    if (!IS_DIGIT(string[i]) || !IS_DIGIT(string[i + 1]) || !IS_DIGIT(string[i + 2]) || !IS_DIGIT(string[i + 3]))
      return (ASN_ERR_ENCODING);
    zoneHour = (string[i++] - '0') * 10;
    zoneHour += string[i++] - '0';
    zoneMinute = (string[i++] - '0') * 10;
    zoneMinute += string[i++] - '0';
    if (zoneHour < 0 || zoneHour > 23 || zoneMinute < 0 || zoneMinute > 59)
      return (ASN_ERR_ENCODING);
  }
  else if (sign != 'Z')
    return (ASN_ERR_ENCODING);
  if (i != len)
    return (ASN_ERR_ENCODING);
  if (sign == '+') {
    hour -= zoneHour;
    minute -= zoneMinute;
  }
  else if (sign == '-') {
    hour += zoneHour;
    minute += zoneMinute;
  }
  if (year < 70)
    year += 100;
  if (minute < 0) {
    minute += 60;
    hour--;
  }
  else if (minute > 59) {
    minute -= 60;
    hour++;
  }
  if (hour < 0) {
    hour += 24;
    day--;
    if (day < 1) {
      month--;
      if (month < 1) {
        month += 12;
        year--;
      }
      day += MONTH_DAYS(year, month);
    }
  }
  else if (hour > 23) {
    hour -= 24;
    day++;
    if (day > MONTH_DAYS(year, month)) {
      day -= MONTH_DAYS(year, month);
      month++;
      if (month > 12) {
        month -= 12;
        year++;
        if (year >= 170)
          return (ASN_ERR_ENCODING);
      }
    }
  }
  *time = (UINT4)second + (UINT4)minute * 60 + (UINT4)hour * 3600 + (UINT4)(day - 1) * DAY;
  for (; month > 1; month--)
    *time += MONTH_DAYS(year, month - 1) * DAY;
  for (; year > 70; year--)
    *time += YEAR_LENGTH(year - 1);
  return (0);
}

int BERDecodeGeneralizedTime(ASN_DECODE_CTX *context, ASN_TIME *value)
{
  if (context->contents.len == 0 || context->contents.data == NULL)
    return (ASN_ERR_ARGUMENT);
  return (DecodeGeneralized(value, context->contents.data, context->contents.len));
}

int DEREncodeGeneralizedTime(ASN_ENCODE_CTX *context, unsigned int tag, unsigned int level, ASN_TIME *value)
{
  int status;
  unsigned char string[32];
  unsigned int len;

  if (value == NULL)
    return (0);
  if ((status = EncodeGeneralized(string, &len, value)) != 0)
    return (status);
  return (ASN_AddElement(context, tag, level, string, len));
}

static int EncodeGeneralized(unsigned char *string, unsigned int *len, ASN_TIME *time)
{
  int status;
  unsigned int i;

  T_memset(string, 0, 26);
  if ((status = ToGreenwich(time)) != 0)
    return (status);
  string[0] = time->year / 1000 + '0';
  string[1] = time->year % 1000 / 100 + '0';
  string[2] = time->year % 100 / 10 + '0';
  string[3] = time->year % 10 + '0';
  string[4] = time->month / 10 + '0';
  string[5] = time->month % 10 + '0';
  string[6] = time->day / 10 + '0';
  string[7] = time->day % 10 + '0';
  string[8] = time->hour / 10 + '0';
  string[9] = time->hour % 10 + '0';
  string[10] = time->minute / 10 + '0';
  string[11] = time->minute % 10 + '0';
  string[12] = time->second / 10 + '0';
  string[13] = time->second % 10 + '0';
  i = 14;
  if (time->microsecond != 0) {
    string[14] = '.';
    string[15] = time->microsecond / 100000 + '0';
    string[16] = time->microsecond % 100000 / 10000 + '0';
    string[17] = time->microsecond % 10000 / 1000 + '0';
    string[18] = time->microsecond % 1000 / 100 + '0';
    string[19] = time->microsecond % 100 / 10 + '0';
    string[20] = time->microsecond % 10 + '0';
    i = 21;
    while (string[i - 1] == '0')
      i--;
  }
  string[i++] = 'Z';
  *len = i;
  return (0);
}

static int DecodeGeneralized(ASN_TIME *time, unsigned char *string, unsigned int len)
{
  int status, hasZone;
  unsigned int field;
  unsigned int i, hour, minute;
  int zone;

  T_memset((POINTER)time, 0, sizeof(*time));
  status = 0;
  hasZone = 0;
  field = 1;
  if (!IS_DIGIT(string[0]) || !IS_DIGIT(string[1]) || !IS_DIGIT(string[2]) || !IS_DIGIT(string[3]) || !IS_DIGIT(string[4]) ||
    !IS_DIGIT(string[5]) || !IS_DIGIT(string[6]) || !IS_DIGIT(string[7]) || !IS_DIGIT(string[8]) || !IS_DIGIT(string[9]))
    return (ASN_ERR_ARGUMENT);
  time->year = (string[0] - '0') * 1000;
  time->year += (string[1] - '0') * 100;
  time->year += (string[2] - '0') * 10;
  time->year += string[3] - '0';
  time->month = (string[4] - '0') * 10;
  time->month += string[5] - '0';
  time->day = (string[6] - '0') * 10;
  time->day += string[7] - '0';
  time->hour = (string[8] - '0') * 10;
  time->hour += string[9] - '0';
  if (time->year > 9999 || time->month < 1 || time->month > 12 || time->day < 1 || time->day > (unsigned int)((time->year % 4 == 0 && time->month == 2) ? 29 : DAYS_IN_MONTH[time->month - 1]) ||
    time->hour > 23)
    return (ASN_ERR_ARGUMENT);
  i = 10;
  while (i < len) {
    if (hasZone) {
      status = ASN_ERR_ARGUMENT;
      break;
    }
    switch (string[i]) {
      case '.':
      case ',':
        i++;
        if ((status = DecodeFraction(time, string, len, &i, field)) != 0)
          return (ASN_ERR_ARGUMENT);
        field = 3;
        break;
      case 'Z':
        i++;
        hasZone = 1;
        break;
      case '+':
      case '-':
        i++;
        if (!IS_DIGIT(string[i]) || !IS_DIGIT(string[i + 1]) || !IS_DIGIT(string[i + 2]) || !IS_DIGIT(string[i + 3])) {
          status = ASN_ERR_ARGUMENT;
          break;
        }
        hour = (string[i] - '0') * 10 + (string[i + 1] - '0');
        minute = (string[i + 2] - '0') * 10 + (string[i + 3] - '0');
        if (hour > 23 || minute > 59) {
          status = ASN_ERR_ARGUMENT;
          break;
        }
        zone = time->zone = minute + hour * 60;
        if (string[i - 1] == '-')
          zone = -zone;
        time->zone = zone;
        i += 4;
        hasZone = 1;
        break;
      default:
        if (!IS_DIGIT(string[i]) || !IS_DIGIT(string[i + 1])) {
          status = ASN_ERR_ARGUMENT;
          break;
        }
        switch (field) {
          case 1:
            time->minute = (string[i] - '0') * 10;
            time->minute += string[i + 1] - '0';
            if (time->minute > 59)
              status = ASN_ERR_ARGUMENT;
            else {
              i += 2;
              field = 2;
            }
            break;
          case 2:
            time->second = (string[i] - '0') * 10;
            time->second += string[i + 1] - '0';
            if (time->second > 59)
              status = ASN_ERR_ARGUMENT;
            else {
              i += 2;
              field = 3;
            }
            break;
          default:
            status = ASN_ERR_ARGUMENT;
        }
    }
    if (status != 0)
      return (status);
  }
  if (status != 0)
    return (status);
  return (ToGreenwich(time));
}

static int ToGreenwich(ASN_TIME *time)
{
  int year, month, day, hour, minute;

  if (time->zone == 0)
    return (0);
  year = time->year;
  month = time->month;
  day = time->day;
  hour = time->hour;
  minute = time->minute;
  minute -= time->zone % 60;
  hour -= time->zone / 60;
  if (minute < 0) {
    minute += 60;
    hour--;
  }
  else if (minute > 59) {
    minute -= 60;
    hour++;
  }
  if (hour < 0) {
    hour += 24;
    day--;
    if (day < 1) {
      month--;
      if (month < 1) {
        month += 12;
        year--;
      }
      day += MONTH_DAYS(year, month);
    }
  }
  else if (hour > 23) {
    hour -= 24;
    day++;
    if (day > MONTH_DAYS(year, month)) {
      day -= MONTH_DAYS(year, month);
      month++;
      if (month > 12) {
        month -= 12;
        year++;
        if (year > 9999)
          return (ASN_ERR_ARGUMENT);
      }
    }
  }
  time->year = year;
  time->month = month;
  time->day = day;
  time->hour = hour;
  time->minute = minute;
  time->zone = 0;
  return (0);
}

/* the digits after a decimal point: a part of an hour, a minute or a second */
static int DecodeFraction(ASN_TIME *time, unsigned char *string, unsigned int len, unsigned int *index, unsigned int field)
{
  int status = 0;
  unsigned int i, start, digits;
  UINT4 value;

  i = *index;
  value = 0;
  start = i;
  for (; i < len; i++) {
    if (IS_DIGIT(string[i]))
      value = value * 10 + (string[i] - '0');
    else if (string[i] == '+' || string[i] == '-' || string[i] == 'Z')
      break;
    else
      return (ASN_ERR_ARGUMENT);
  }
  digits = i - start;
  if (digits > 6)
    return (ASN_ERR_ARGUMENT);
  for (; digits < 6; digits++)
    value *= 10;
  *index = i;
  switch (field) {
    case 1:
      value = (value % 1000000) * 3600L;
      time->minute = value / 60;
      time->second = value % 60;
      break;
    case 2:
      value = (value % 1000000) * 60L;
      time->second = value / 60;
      time->microsecond = value % 60;
      break;
    case 3:
      time->microsecond = value;
      break;
    default:
      status = ASN_ERR_ARGUMENT;
  }
  return (status);
}
