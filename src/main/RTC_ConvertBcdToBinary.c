#include "types.h"
u32 RTC_ConvertBcdToBinary(u32 bcdValue) {
    s32 i;
    s32 validationShift;
    u32 binaryValue;
    u32 placeValue;
    s32 conversionShift;
    s32 j;

    validationShift = i = binaryValue = 0;
    do {
        if (((bcdValue >> validationShift) & 0xf) >= 10) return 0;
        i++;
        validationShift += 4;
    } while (i < 8);

    conversionShift = j = 0;
    placeValue = 1;
    do {
        binaryValue += placeValue * ((bcdValue >> conversionShift) & 0xf);
        placeValue = placeValue * 10;
        j++;
        conversionShift += 4;
    } while (j < 8);
    return binaryValue;
}
