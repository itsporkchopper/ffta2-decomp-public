#include "types.h"
typedef struct { u8 pad[0x10]; u8 name[4]; s16 f14; u8 f16; u8 f17; u8 f18; u8 f19; } E;
typedef struct { u8 pad[0x70]; u32 f70; u8 pad2[4]; u8 f78 : 1; } O;
extern u32 EventScript_GetSceneMode(void);
extern void Sound_PlayBattleEffect(u32);
extern E *UnitActorManager_FindUnusedFrameSequenceSlot(O *);
extern void Map_GetTileSurfaceWorldPosition(u8 *, u8 *, u8 *, u32, u32);
extern void Map_ProjectWorldPositionVector(u8 *, u8 *);
extern s32 Map_GetWorldPositionDepthOffsetThunk(u8 *);
extern u32 List_Prepend(u32, E *);
void UnitActorManager_QueueFrameSequenceAtTile(O *o, u32 b, u32 c, u32 d, u32 e)
{
    E *p;
    struct { u8 buf[8]; } s;
    if (EventScript_GetSceneMode() == 2) return;
    if (o->f78) return;
    if (e) Sound_PlayBattleEffect(0x2d); else Sound_PlayBattleEffect(0x2e);
    p = UnitActorManager_FindUnusedFrameSequenceSlot(o);
    if (p == 0) return;
    Map_GetTileSurfaceWorldPosition(s.buf, s.buf + 2, s.buf + 4, b, c);
    Map_ProjectWorldPositionVector((u8 *)p + 0x10, s.buf);
    p->f14 = p->f14 + (Map_GetWorldPositionDepthOffsetThunk(s.buf) + 6);
    p->f17 = 0;
    p->f18 = 0;
    p->f16 = 0;
    p->f19 = 1;
    if (d) p->f19 |= 2;
    o->f70 = List_Prepend(o->f70, p);
}
