#ifndef FFTA2_UNIT_ACTOR_AFTERIMAGE_H
#define FFTA2_UNIT_ACTOR_AFTERIMAGE_H

#include "sprite_instance.h"

struct UnitActor;

/* A list entry followed by capacity snapshot slots in the same allocation. */
typedef struct UnitActorAfterimage {
    struct UnitActorAfterimage *next;
    struct UnitActorAfterimage *prev;
    u8 pad08[4];
    s32 unitKey;
    struct UnitActor *actor;
    s16 capacity;
    u8 pad16[2];
    u16 color;
    u8 pad1a[2];
    SpriteInstance snapshots[];
} UnitActorAfterimage;
SYSTEM_DATA_ASSERT_SIZE(UnitActorAfterimage, 0x1c);

/* The afterimage list in the battle script VM client context. */
typedef struct {
    u8 pad[0x11c];
    UnitActorAfterimage *afterimages;
} BattleScriptAfterimageContext;

SpriteInstance *UnitActorAfterimage_AcquireInstance(UnitActorAfterimage *afterimages);
void UnitActorAfterimage_Update(UnitActorAfterimage *afterimages);
void UnitActorAfterimage_Destroy(UnitActorAfterimage *afterimages);

#endif
