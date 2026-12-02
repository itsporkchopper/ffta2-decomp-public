#include "battle_context.h"
#include "unit_actor.h"

#include "efx_node.h"

u32 gClearedFogDensityTable[8];
u32 gFogDensityTable[8];
s32 gActiveFogEffectCount;

extern u32 Curve_EvaluateColorChannels(void *curve, u32 time);
extern s32 Curve_EvaluateChannel(void *curve, u32 time);
extern void G3X_SetFogTable(u32 tableAddress);
extern void Map_SetLayerFogEnabled(s32 layer, s32 enabled);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_SetFogEnabled(UnitActor *actor, s32 enabled);

void Fog_UpdateParameters(EfxFogElement *effect);

static inline void SetFogColor(u16 fogColorBgr555, s32 alpha)
{
    *(vu32 *)0x4000358 = (u32)(fogColorBgr555 | (alpha << 16));
}

s32 Fog_InitializeEffectState(EfxFogElement *effect, EfxNode *emissionNodeAddress, s32 emissionInputFx12)
{
    gActiveFogEffectCount++;
    if (EfxElement_InitializeCommonState(&effect->base, emissionNodeAddress, emissionInputFx12) == 0) {
        return 0;
    }
    Fog_UpdateParameters(effect);
    return 1;
}

s32 EfxElement_UpdateFog(EfxFogElement *effect, struct EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 commonUpdateResult = EfxElement_UpdateCommonState(&effect->base, node, evaluationIncrementFx12);
    if (commonUpdateResult == 0) {
        return commonUpdateResult;
    }
    Fog_UpdateParameters(effect);
    return commonUpdateResult;
}

void Fog_UpdateParameters(EfxFogElement *effect)
{
    EfxFogElementResource *effectDefinition = (EfxFogElementResource *)effect->base.elementResource;
    volatile u32 evaluatedColorCopy;
    u32 evaluatedColor;
    u32 t;
    u8 densityWordIndex;
    UnitActor *actorLink;
    s32 densityValue;
    s32 x;
    u16 fogColorBgr555;

    evaluatedColor = Curve_EvaluateColorChannels(&effectDefinition->color, effect->base.evaluationIndex);
    effect->color.rgba = evaluatedColor;
    evaluatedColorCopy = evaluatedColor;
    effect->color.channels[0] <<= 1;
    if (effect->color.channels[0] > 0x1f) {
        effect->color.channels[0] = 0x1f;
    }
    effect->color.channels[1] <<= 1;
    if (effect->color.channels[1] > 0x1f) {
        effect->color.channels[1] = 0x1f;
    }
    effect->color.channels[2] <<= 1;
    if (effect->color.channels[2] > 0x1f) {
        effect->color.channels[2] = 0x1f;
    }
    fogColorBgr555 = (effect->color.channels[0] | (effect->color.channels[1] << 5) | (effect->color.channels[2] << 10));
    effect->color.channels[3] <<= 1;
    if (effect->color.channels[3] > 0x1f) {
        effect->color.channels[3] = 0x1f;
    }
    SetFogColor(fogColorBgr555, effect->color.channels[3]);
    effect->density = Curve_EvaluateChannel(&effectDefinition->density, effect->base.evaluationIndex);
    effect->density >>= 12;
    if (effect->density > 0x7f) {
        effect->density = 0x7f;
    }
    densityWordIndex = 0;
    goto c;
b:
    densityValue = effect->density;
    gFogDensityTable[densityWordIndex] = densityValue | (densityValue << 8) | (densityValue << 16) | (densityValue << 24);
    densityWordIndex++;
c:
    if (densityWordIndex < 8) goto b;
    G3X_SetFogTable((u32)gFogDensityTable);
    if (effectDefinition->fogTargets & 1) {
        Map_SetLayerFogEnabled(0, 1);
    } else {
        Map_SetLayerFogEnabled(0, 0);
    }
    if (effectDefinition->fogTargets & 2) {
        Map_SetLayerFogEnabled(2, 1);
    } else {
        Map_SetLayerFogEnabled(2, 0);
    }
    if (effectDefinition->fogTargets & 4) {
        Map_SetLayerFogEnabled(1, 1);
    } else {
        Map_SetLayerFogEnabled(1, 0);
    }
    if (effectDefinition->fogTargets & 8) {
        actorLink = Battle_GetContext()->actorManager.activeActorHead;
        densityValue = 1;
        goto c2;
    b2:
        UnitActor_SetFogEnabled(actorLink, densityValue);
        actorLink = actorLink->next;
    c2:
        if (actorLink != 0) goto b2;
        return;
    }
    actorLink = Battle_GetContext()->actorManager.activeActorHead;
    densityValue = 0;
    goto c3;
b3:
    UnitActor_SetFogEnabled(actorLink, densityValue);
    actorLink = actorLink->next;
c3:
    if (actorLink != 0) goto b3;
}

void Fog_NoopDraw(void)
{
}

void Fog_CleanupEffectState(EfxFogElement *effect)
{
    u8 densityWordIndex = 0;
    EfxFogElementResource *effectDefinition = (EfxFogElementResource *)effect->base.elementResource;
    UnitActor *actorLink;
    s32 fogEnabled;
    goto c;
b:
    gClearedFogDensityTable[densityWordIndex] = 0;
    densityWordIndex++;
c:
    if (densityWordIndex < 8) goto b;
    G3X_SetFogTable((u32)gClearedFogDensityTable);
    if (effectDefinition->fogTargets & 1) {
        Map_SetLayerFogEnabled(0, 0);
    }
    if (effectDefinition->fogTargets & 2) {
        Map_SetLayerFogEnabled(2, 0);
    }
    if (effectDefinition->fogTargets & 4) {
        Map_SetLayerFogEnabled(1, 0);
    }
    if (effectDefinition->fogTargets & 8) {
        actorLink = Battle_GetContext()->actorManager.activeActorHead;
        fogEnabled = 0;
        goto c2;
    b2:
        UnitActor_SetFogEnabled(actorLink, fogEnabled);
        actorLink = actorLink->next;
    c2:
        if (actorLink != 0) goto b2;
    }
    gActiveFogEffectCount--;
}
