#include "types.h"

extern u32 Msg_GetStringFromTable(u32 a, u32 b);
extern u32 Text_GetNextSegment(void);

u8 MenuWidget_CollectStringSegments(u32 stringTable, u32 *out, u32 max)
{
    u8 segmentCount = 0;
    u32 segment = Msg_GetStringFromTable(stringTable, 0);
    goto cond;
body:
    out[segmentCount] = segment;
    segmentCount = segmentCount + 1;
    if (segmentCount >= max) {
        goto done;
    }
    segment = Text_GetNextSegment();
cond:
    if (segment != 0) goto body;
done:
    return segmentCount;
}
