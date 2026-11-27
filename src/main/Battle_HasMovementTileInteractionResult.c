#include "types.h"
typedef struct { u8 pad[0xc930]; u32 f930; } G;
extern G *Battle_GetContext(void);
BOOL Battle_HasMovementTileInteractionResult(void)
{
    return (Battle_GetContext()->f930 & 4) != 0;
}
