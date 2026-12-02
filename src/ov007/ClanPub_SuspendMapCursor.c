#include "types.h"

extern void MapCursor_SetSuspended(u32 suspended);

void ClanPub_SuspendMapCursor(void)
{
    MapCursor_SetSuspended(1);
}
