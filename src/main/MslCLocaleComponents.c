#include "msl_locale.h"

extern u16 gMslCLocaleCollationTable[96];
extern char gMslCLocaleAmPmStorage[];
extern char gMslCLocaleDateTimeFormatStorage[];
extern char gMslCLocaleTwelveHourFormat[];
extern char gMslCLocaleDateFormatStorage[];
extern char gMslCLocaleTimeFormatStorage[];
extern char gMslCLocaleDayNamesStorage[];
extern char gMslCLocaleMonthNamesStorage[];
extern char gMslCLocaleTimeZoneStorage[];

MslLocaleCharacterConversions gMslCLocaleCharacterConversions = {
    __mbtowc_noconv,
    __wctomb_noconv,
};

MslLocaleCollation gMslCLocaleCollation = {
    32,
    110,
    0,
    gMslCLocaleCollationTable,
};

MslLocaleTime gMslCLocaleTime = {
    gMslCLocaleAmPmStorage,
    gMslCLocaleDateTimeFormatStorage,
    gMslCLocaleTwelveHourFormat,
    gMslCLocaleDateFormatStorage,
    gMslCLocaleTimeFormatStorage,
    gMslCLocaleDayNamesStorage,
    gMslCLocaleMonthNamesStorage,
    gMslCLocaleTimeZoneStorage,
};
