#include "types.h"

extern s32 Stub_ReturnZero(s32 a, s32 b);

s32 UiList_NoopMessageHandler(s32 a, s32 *p)
{
    if (*p == 1) {
        return 0;
    }
    return Stub_ReturnZero(a, 0);
}
