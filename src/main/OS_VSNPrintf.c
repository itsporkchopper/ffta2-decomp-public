#include "types.h"

extern s32 StdFormat_FormatVaList(s8 *dst, u32 len, const s8 *fmt, s8 *ap);

s32 OS_VSNPrintf(s8 *dst, u32 len, const s8 *fmt, s8 *ap)
{
    return StdFormat_FormatVaList(dst, len, fmt, ap);
}
