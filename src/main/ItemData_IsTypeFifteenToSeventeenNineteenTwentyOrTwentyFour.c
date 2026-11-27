#include "types.h"
typedef struct { u16 a; } S;
extern S *ItemData_GetRecord(void);
BOOL ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(void)
{
    switch (ItemData_GetRecord()->a) {
    case 0xf: case 0x10: case 0x11: case 0x13: case 0x14: case 0x18:
        return 1;
    case 0x12: case 0x15: case 0x16: case 0x17:
    default:
        return 0;
    }
}
