#include "types.h"

extern s32 ItemSelect_ConsumeResult(void *selector, void *result);

s32 ItemSelect_TryConsumeResult(u8 *itemSelector, void *resultOut)
{
    if (itemSelector == 0) return 0;
    switch (itemSelector[0x7c]) {
    case 0x13:
        return ItemSelect_ConsumeResult(itemSelector, resultOut);
    case 0x14:
    case 0x15:
        break;
    }
    return 0;
}
