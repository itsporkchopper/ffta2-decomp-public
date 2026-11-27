#include "types.h"

typedef struct { u8 pad[0x74]; s32 n; } C;

void Battle_PushAiTileListLevel(C *c)
{
    c->n++;
}
