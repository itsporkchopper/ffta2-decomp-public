#include "types.h"

extern s32 ItemSelect_ConsumeResult(void *o, void *r);

s32 ItemSelect_TryConsumeResult(u8 *o, void *r)
{
    if (o == 0) return 0;
    switch (o[0x7c]) {
    case 0x13:
        return ItemSelect_ConsumeResult(o, r);
    case 0x14:
    case 0x15:
        break;
    }
    return 0;
}
