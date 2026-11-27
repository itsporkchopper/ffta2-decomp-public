#include "types.h"
typedef struct N { u8 pad[0x18]; u32 f18; void (*f1c)(struct N *); } N;
extern N *data_0212ef14;
extern void Battle_BuildTileSearchCostGrid(N *);
extern void Battle_RemoveTileSearchRequestFromQueue(N *);
void Battle_ProcessTileSearchRequestQueue(void)
{
    goto cond;
body:
    data_0212ef14->f18 |= 4;
    Battle_BuildTileSearchCostGrid(data_0212ef14);
    data_0212ef14->f18 |= 1;
    data_0212ef14->f18 &= ~4;
    if (data_0212ef14->f1c != 0) data_0212ef14->f1c(data_0212ef14);
    Battle_RemoveTileSearchRequestFromQueue(data_0212ef14);
cond:
    if (data_0212ef14 != 0) goto body;
}
