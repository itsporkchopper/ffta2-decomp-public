#include "types.h"
typedef struct { u8 pad[8]; u8 a; u8 b; } D;
typedef struct { u8 pad[0xc]; D **p; u8 pad2[0x20]; s16 x; u16 pad3; s16 y; } S;
extern void UnitActor_SyncTilePlacement(S *s);
void UnitActor_SyncTilePlacementFromWorldPosition(S *s)
{
    D *d = *s->p;
    d->a = s->x / 32;
    d->b = s->y / 32;
    UnitActor_SyncTilePlacement(s);
}
