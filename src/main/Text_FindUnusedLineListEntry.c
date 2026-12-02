#include "types.h"

typedef struct {
    u32 f0;
    u32 entryCount;
} TextLineList;

void *Text_FindUnusedLineListEntry(TextLineList *lineList)
{
    u32 i = 0;
    goto cond;
body:
    {
        u32 *p = (u32 *)((u8 *)lineList + i * 0x38);
        if (p[5] == 0) {
            return (u8 *)lineList + 0xc + i * 0x38;
        }
    }
    i = (u16)(i + 1);
cond:
    if (i < ((volatile TextLineList *)lineList)->entryCount) goto body;
    return 0;
}
