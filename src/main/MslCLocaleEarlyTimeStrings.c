// linker-alias: gMslCLocaleTimeFormatStorage gMslCLocaleTimeZoneStorage 0x4 .data
// linker-alias: gMslCLocaleAmPmStorage gMslCLocaleTimeZoneStorage 0x8 .data

char gMslCLocaleTimeZoneStorage[16] =
    "" "\0\0\0\0"
    "%T" "\0\0"
    "AM|PM";
