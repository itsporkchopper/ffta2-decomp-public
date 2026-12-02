#ifndef BATTLE_EFFECT_ACTOR_PALETTE_REFRESH_STORAGE_H
#define BATTLE_EFFECT_ACTOR_PALETTE_REFRESH_STORAGE_H

#include "types.h"

typedef struct {
    u32 pending;
    u32 unit;
    u32 actor;
    u32 sourcePaletteAddress;
    u32 paletteByteCount;
} BattleEffectActorPaletteRefreshRequest;

extern BattleEffectActorPaletteRefreshRequest gBattleEffectActorPaletteRefreshRequestStorage;

#endif
