#include "types.h"
void MapView_CancelMove(u8 *move)
{
    *(u16 *)(move + 0x10) = 0;
}
