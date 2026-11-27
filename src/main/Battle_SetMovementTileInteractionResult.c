#include "types.h"
typedef struct { u8 pad[0xc930]; u32 f930; } G;
extern G *Battle_GetContext(void);
void Battle_SetMovementTileInteractionResult(s32 a)
{
    if (a != 0) {
        Battle_GetContext()->f930 |= 4;
    } else {
        Battle_GetContext()->f930 &= ~4;
    }
}
