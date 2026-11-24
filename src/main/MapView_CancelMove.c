#include "types.h"
void MapView_CancelMove(u8 *o)
{
    *(u16 *)(o + 0x10) = 0;
}
