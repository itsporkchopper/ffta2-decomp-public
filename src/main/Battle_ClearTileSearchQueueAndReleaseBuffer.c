#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G data_0212ef14;
extern void Battle_RemoveTileSearchRequestFromQueue(void);
extern void Mem_Free(u32);
void Battle_ClearTileSearchQueueAndReleaseBuffer(void)
{
    goto cond;
body:
    Battle_RemoveTileSearchRequestFromQueue();
cond:
    if (data_0212ef14.f0 != 0) goto body;
    if (data_0212ef14.f4 == 0) return;
    Mem_Free(data_0212ef14.f4);
    data_0212ef14.f4 = 0;
}
