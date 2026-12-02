#ifndef MSL_LOCALE_H
#define MSL_LOCALE_H

#include "types.h"

typedef struct {
    s32 (*decodeMultibyte)(u16 *, const char *, u32);
    s32 (*encodeWideCharacter)(char *, u16);
} MslLocaleCharacterConversions;

typedef struct {
    s32 characterStartValue;
    s32 characterCollationTableSize;
    s16 specialAccents;
    u16 *characterCollationTable;
} MslLocaleCollation;

typedef struct {
    char *amPm;
    char *dateTimeFormat;
    char *twelveHourFormat;
    char *dateFormat;
    char *timeFormat;
    char *dayNames;
    char *monthNames;
    char *timeZone;
} MslLocaleTime;

typedef struct {
    MslLocaleTime *time;
    MslLocaleCollation *collation;
    MslLocaleCharacterConversions *characterConversions;
} MslLocale;

extern MslLocaleCharacterConversions gMslCLocaleCharacterConversions;
extern MslLocaleCollation gMslCLocaleCollation;
extern MslLocaleTime gMslCLocaleTime;
extern MslLocale gMslCurrentLocale;

s32 __mbtowc_noconv(u16 *destination, const char *source, u32 maxBytes);
s32 __wctomb_noconv(char *destination, u16 character);
s32 wctomb(char *destination, u16 character);

#endif
