#include "types.h"

typedef struct {
    u8 pad[0x1c];
    u32 pad0 : 4;
    u32 v : 8;
    u32 rest : 20;
} S;

void UiElements_SetListRowTextYOffset(S *s, u8 listRowTextYOffset)
{
    s->v = listRowTextYOffset;
}
