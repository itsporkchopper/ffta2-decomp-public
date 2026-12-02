#include "types.h"
extern BOOL WorldMap_IsMusicChangeComplete(void);
BOOL WorldMap_IsMusicChangeCompleteThunk(void)
{
    return WorldMap_IsMusicChangeComplete();
}
