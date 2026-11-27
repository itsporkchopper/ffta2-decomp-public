#include "types.h"

extern const u8 gJobLabelIdsByAtlasIndexStorage[];

u32 JobLabel_GetAtlasIndex(u32 jobLabelId)
{
    u32 i;
    i = 0;
    goto c;
b:
    if (gJobLabelIdsByAtlasIndexStorage[i] == jobLabelId) return i;
    i++;
    i = (u8)i;
c:
    if (gJobLabelIdsByAtlasIndexStorage[i] != 0) goto b;
    return 0;
}
