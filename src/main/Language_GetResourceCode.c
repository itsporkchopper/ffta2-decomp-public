#include "types.h"

extern s8 data_02125a1c[];
extern u8 data_0211be04[];
extern u8 data_0211be08[];
extern u8 data_0211be0c[];
extern u8 data_0211be10[];
extern u8 data_0211be14[];

u8 *Language_GetResourceCode(void)
{
    switch (data_02125a1c[2]) {
    case 0:
        return data_0211be04;
    case 1:
        return data_0211be08;
    case 2:
        return data_0211be0c;
    case 3:
        return data_0211be10;
    default:
        return data_0211be14;
    }
}
