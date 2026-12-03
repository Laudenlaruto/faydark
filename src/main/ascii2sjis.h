// Unit main/Ascii2Sjis.
#ifndef ASCII2SJIS_H
#define ASCII2SJIS_H

struct AsciiRange {
    unsigned short sjis;        // 0x0: Shift-JIS code of the first character of the range
    unsigned short ascii;       // 0x2: its ASCII code
};

extern AsciiRange ascii_table[];    // digits, upper case, lower case
extern int soundGroupLimit[];       // the table of the punctuation codes lies inside this data, at +0xB4
#define asciiPunctuation ((unsigned short (*)[2])((char *)soundGroupLimit + 0xB4))
#define asciiRanges ascii_table

unsigned int Ascii2Sjis(unsigned char c);
void AsciiString2Sjis(unsigned char *src, unsigned short *dst);

#endif
