#include "types.h"
typedef struct { u32 w; u32 x; } W;
typedef struct { u8 b; u8 p[7]; } B;
extern const W gMenuWidgetFirstStateFilterMask[];
extern const B gMenuWidgetStateFilterMappingTail[];
s32 MenuWidget_StateMatchesFilterMask(u32 a, u32 m)
{
    u32 i = 0;
    goto cond;
body:
    if (a == gMenuWidgetStateFilterMappingTail[i].b) {
        if (m & gMenuWidgetFirstStateFilterMask[i].w) return 1;
    }
    i++;
cond:
    if (i < 3) goto body;
    return 0;
}
