#include "types.h"

extern u32 MenuWidget_ReadEntryGridResult(void *s, void *out);

u32 MenuWidget_TryReadEntryGridResult(u8 *s, void *out)
{
    if (s == 0) return 0;
    switch (s[0x7c]) {
    case 10:
        return MenuWidget_ReadEntryGridResult(s, out);
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    }
    return 0;
}
