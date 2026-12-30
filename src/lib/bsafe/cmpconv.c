#include "cmp.h"

/* Conversions of big numbers from and to octets, windows of bits, Montgomery form */

int CMP_OctetStringToCMPInt(unsigned char *octets, unsigned int octetsLen, CMPInt *number)
{
  int status, i, j, words, rest;
  unsigned int fullWords;
  unsigned char *octet;
  CMPWord *value;

  if (octetsLen == 0)
    return (258);
  rest = (octetsLen + 7) / 8;
  words = (rest != 0) ? rest : 1;
  fullWords = octetsLen / 8;
  if (number->space < words) {
    if ((status = CMP_reallocNoCopy(words + 1, number)) != 0)
      return (status);
  }
  number->length = words;
  octet = octets + octetsLen - 1;
  value = number->value;
  for (i = 0; i < (int)fullWords; i++) {
    *value = *octet;
    for (j = 1; j < 8; j++)
      *value |= (CMPWord)octet[-j] << (8 * j);
    octet -= 8;
    value++;
  }
  rest = 8 * fullWords;
  if (rest < (int)octetsLen) {
    rest = octetsLen - rest;
    *value = *octet;
    for (j = 1; j < rest; j++)
      *value |= (CMPWord)octet[-j] << (8 * j);
  }
  CMP_TRIM(number);
  return (0);
}

int CMP_CMPIntToOctetString(CMPInt *number, unsigned int maxOctetsLen, unsigned int *octetsLen, unsigned char *octets)
{
  int i, j, length;
  CMPWord *value, word;
  unsigned char byte;

  length = number->length;
  *octetsLen = 8 * length;
  value = &number->value[length - 1];
  word = *value--;
  i = 7;
  byte = (unsigned char)((word >> 56) & 0xff);
  while (i > 0 && byte == 0) {
    i--;
    byte = (unsigned char)((word >> (8 * i)) & 0xff);
    (*octetsLen)--;
  }
  if (byte == 0) {
    if (*octetsLen != 1)
      return (260);
    if (maxOctetsLen < *octetsLen)
      return (261);
    octets[0] = 0;
    return (0);
  }
  if (maxOctetsLen < *octetsLen)
    return (261);
  *octets++ = byte;
  for (j = i - 1; j >= 0; j--)
    *octets++ = (unsigned char)((word >> (8 * j)) & 0xff);
  for (i = 1; i < length; i++) {
    word = *value--;
    *octets++ = (unsigned char)((word >> 56) & 0xff);
    *octets++ = (unsigned char)((word >> 48) & 0xff);
    *octets++ = (unsigned char)((word >> 40) & 0xff);
    *octets++ = (unsigned char)((word >> 32) & 0xff);
    *octets++ = (unsigned char)((word >> 24) & 0xff);
    *octets++ = (unsigned char)((word >> 16) & 0xff);
    *octets++ = (unsigned char)((word >> 8) & 0xff);
    *octets++ = (unsigned char)(word & 0xff);
  }
  return (0);
}

int CMP_CMPIntToFixedLenOctetStr(CMPInt *number, unsigned int fixedLen, unsigned int maxOctetsLen, unsigned int *octetsLen,
  unsigned char *octets)
{
  unsigned int len;
  int i;

  if (maxOctetsLen < fixedLen)
    return (268);
  len = (CMP_BitLengthOfCMPInt(number) + 7) / 8;
  if (fixedLen < len)
    return (268);
  if (len < fixedLen) {
    for (i = 0; i < (int)(fixedLen - len); i++)
      octets[i] = 0;
    *octetsLen = fixedLen;
    return (CMP_CMPIntToOctetString(number, maxOctetsLen, &len, octets + i));
  }
  return (CMP_CMPIntToOctetString(number, maxOctetsLen, octetsLen, octets));
}

int CMP_ConvertToMont(CMPInt *number, CMPInt *modulus, CMPInt *result)
{
  int status, i, length, need;
  CMPInt shifted;

  length = modulus->length;
  if (length < number->length)
    return (264);
  if (length == number->length) {
    for (i = length - 1; i >= 0; i--) {
      if (modulus->value[i] != number->value[i])
        break;
    }
    if (i < 0)
      return (264);
    if (modulus->value[i] < number->value[i])
      return (264);
  }
  need = 2 * length + 1;
  CMP_Constructor(&shifted);
  do {
    if ((status = CMP_reallocNoCopy(need, &shifted)) != 0)
      break;
    if ((status = CMP_Move(number, &shifted)) != 0)
      break;
    if ((status = CMP_ShiftLeftByCMPWords(length, &shifted)) != 0)
      break;
    status = CMP_ModularReduce(&shifted, modulus, result);
  } while (0);
  CMP_Destructor(&shifted);
  return (status);
}

/* the next window of at most maxBits bits, from "position" down: how many bits it takes, zeros in front included, and its odd value */
int CMP_GetBitsAtIndex(CMPInt *number, int position, int maxBits, int *bitCount, int *window)
{
  int word, shift, zeros, available;
  CMPWord *value, bits;

  value = number->value;
  zeros = 0;
  word = position / CMP_WORD_SIZE;
  shift = position - word * CMP_WORD_SIZE;
  bits = value[word];
  bits <<= 63 - shift;
  word--;
  while (!(bits & CMP_TOP_BIT)) {
    position--;
    shift--;
    zeros++;
    if (position < 0) {
      *bitCount = zeros;
      *window = (int)(bits >> 63);
      return (0);
    }
    if (shift < 0) {
      bits = value[word];
      word--;
      shift = 63;
    }
    else
      bits <<= 1;
  }
  available = shift + 1;
  if (available < maxBits) {
    if (word >= 0)
      bits |= value[word] >> available;
    else
      maxBits = available;
  }
  bits >>= CMP_WORD_SIZE - maxBits;
  while (!(bits & 1)) {
    bits >>= 1;
    maxBits--;
  }
  *bitCount = zeros + maxBits;
  *window = (int)bits;
  return (0);
}
