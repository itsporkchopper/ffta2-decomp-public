#include "types.h"
s32 FSi_StrNICmp(u8 *str1, u8 *str2, u32 length) {
    u32 i;
    for (i = 0; i < length; i++) {
        u32 foldedChar1 = str1[i] - 0x41;
        u32 foldedChar2 = str2[i] - 0x41;
        if (foldedChar1 <= 0x19) foldedChar1 += 0x20;
        if (foldedChar2 <= 0x19) foldedChar2 += 0x20;
        if (foldedChar1 != foldedChar2) return foldedChar1 - foldedChar2;
    }
    return 0;
}
