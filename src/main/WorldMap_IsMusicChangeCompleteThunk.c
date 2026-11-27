#include "types.h"
extern void WorldMap_IsMusicChangeComplete(void);
void WorldMap_IsMusicChangeCompleteThunk(void)
{
    WorldMap_IsMusicChangeComplete();
}
