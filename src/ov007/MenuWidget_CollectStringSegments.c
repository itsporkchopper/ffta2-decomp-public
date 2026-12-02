#include "types.h"

extern u8 *Msg_GetStringFromTable(u8 *table, s32 recordIndex);
extern u8 *Text_GetNextSegment(u8 *encodedText);

u8 MenuWidget_CollectStringSegments(u32 stringTable, u32 *out, u32 max)
{
    u8 segmentCount = 0;
    u8 *segment = Msg_GetStringFromTable((u8 *)stringTable, 0);
    goto cond;
body:
    out[segmentCount] = (u32)segment;
    segmentCount = segmentCount + 1;
    if (segmentCount >= max) {
        goto done;
    }
    segment = Text_GetNextSegment(segment);
cond:
    if (segment != 0) goto body;
done:
    return segmentCount;
}
