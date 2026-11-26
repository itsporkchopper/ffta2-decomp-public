#include "types.h"

extern void MapCursor_SetSuspended(u32 a);

void ClanPub_SuspendMapCursor(void)
{
    MapCursor_SetSuspended(1);
}
