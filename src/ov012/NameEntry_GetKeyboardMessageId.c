#include "types.h"

typedef struct { u16 h[8]; } E;
extern E gNameEntryFirstKeyboardLayoutMessageBases[];

u16 NameEntry_GetKeyboardMessageId(u8 *keyboard, s32 row, s32 column)
{
    s32 cellIndex;
    if (row < 0 || row >= keyboard[0x87]) return 0xffff;
    if (column < 0 || column >= keyboard[0x88]) return 0xffff;
    cellIndex = keyboard[0x88] * row + column;
    return cellIndex + gNameEntryFirstKeyboardLayoutMessageBases[keyboard[0x85]].h[keyboard[0x86]];
}
