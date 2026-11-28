#include "types.h"

struct WorldMapNodeStateEffectSlotPrefixView;
typedef struct {
    u8 pad0[2];
    s16 removalState;
    u8 pad4[8];
    s32 baseMapX;
    s32 baseMapY;
    s32 effectChoice;
    u8 pad18[4];
    s8 f1c;
    s8 stateEffectCountdown;
    s8 stateEffectPhase;
    s8 stateEffectCountdownEnabled;
    struct WorldMapNodeStateEffectSlotPrefixView *effectSlot;
    u8 pad24[4];
    s32 f28;
    s32 f2c;
} WorldMapNodeStateEffectAccess;

typedef struct WorldMapNodeStateEffectSlotPrefixView {
    u8 pad0[2];
    s16 transformMode;
    s32 positionX;
    s32 positionY;
    s32 verticalOffset;
    s32 effectHandle;
    s32 transformMatrix[12];
    s32 scale;
    s32 depth;
    s32 spriteAlphaMultiplier;
} WorldMapNodeStateEffectSlotPrefixView;

typedef struct {
    u8 pad0[0x204];
    WorldMapNodeStateEffectSlotPrefixView *nodeStateEffectSlots[16];
    s8 cachedNodeStates[16];
    u8 pad1[0x8360 - 0x254];
    WorldMapNodeStateEffectAccess *nodeEntries;
} WorldMapNodeStateEffectContextPrefixView;

extern WorldMapNodeStateEffectContextPrefixView *gWorldMap;
extern s32 SaveData_GetByteVariable(u16 variableIndex);
extern s32 SaveData_GetFlag(u16 flagIndex);
extern void SaveData_SetFlag(u16 flagIndex, s32 flagValue);
extern void SaveData_SetByteVariable(u16 variableIndex, s32 value);
extern s32 EfxCommon_CreateInstanceHandleThunk(u8 sequenceResourceIndex, void *drawTransformMatrixAddress, void *spriteAlphaMultiplierAddress);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32 instanceHandle, s32 sequenceId);
extern void Efx_RequestHandleRelease(s32 instanceHandle);
extern void WorldMap_PlaySound(s32 soundCode);
extern void WorldMap_ReleaseNodeStateEffect(s32 localNodeIndex);
extern WorldMapNodeStateEffectSlotPrefixView *WorldMap_AllocateEffectSlot(void);

#define EN(i) (gWorldMap->nodeEntries + (i))
#define FLG8391 (*(s8 *)((u8 *)gWorldMap + 0x8391))

void WorldMap_UpdateNodeStateEffect(s32 nodeIndex, s32 localNodeIndex, s32 nonzeroStateUpdatesEnabled, s32 *stateChangeSoundPlayed, s32 *pendingStateSoundPlayed)
{
    s32 savedNodeState;
    WorldMapNodeStateEffectAccess *nodeEntry = EN(localNodeIndex);
    savedNodeState = SaveData_GetByteVariable(nodeIndex + 0xe4);

    switch (savedNodeState) {
    case 9:
        return;
    case 0xa:
    case 0xb:
        if (nonzeroStateUpdatesEnabled == 0) return;
        if (SaveData_GetFlag(nodeIndex + 0x58d) == 0) return;
        if (FLG8391 == 0) return;
        if (nodeEntry->stateEffectCountdown != 0) {
            if (nodeEntry->stateEffectCountdownEnabled != 0) {
                nodeEntry->stateEffectCountdown = nodeEntry->stateEffectCountdown - 1;
            }
            return;
        }
        {
            WorldMapNodeStateEffectSlotPrefixView *existingEffectSlot = nodeEntry->effectSlot;
            s32 existingEffectHandle = existingEffectSlot->effectHandle;
            s32 replacementEffectHandle;
            switch (nodeEntry->stateEffectPhase) {
            case 0:
                EfxCommon_StartCachedInstanceSequenceFromByteId(existingEffectHandle, 2);
                nodeEntry->stateEffectPhase = 1;
                nodeEntry->stateEffectCountdown = 0x3c;
                if (*stateChangeSoundPlayed == 0) {
                    WorldMap_PlaySound(0x8004);
                    *stateChangeSoundPlayed = 1;
                }
                return;
            case 1:
                Efx_RequestHandleRelease(existingEffectHandle);
                nodeEntry->effectChoice = 9;
                replacementEffectHandle = EfxCommon_CreateInstanceHandleThunk(9, &nodeEntry->effectSlot->transformMatrix[0], &nodeEntry->effectSlot->spriteAlphaMultiplier);
                nodeEntry->effectSlot->effectHandle = replacementEffectHandle;
                EfxCommon_StartCachedInstanceSequenceFromByteId(replacementEffectHandle, 3);
                nodeEntry->stateEffectPhase = 2;
                nodeEntry->stateEffectCountdown = 0x3c;
                if (*stateChangeSoundPlayed == 0) {
                    WorldMap_PlaySound(0x8003);
                    *stateChangeSoundPlayed = 1;
                }
                return;
            case 2:
                SaveData_SetFlag(nodeIndex + 0x58d, 0);
                nodeEntry->stateEffectPhase = 0;
                SaveData_SetByteVariable(nodeIndex + 0xe4, 9);
                return;
            }
        }
        return;
    case 0x19:
        if (nonzeroStateUpdatesEnabled == 0) return;
        gWorldMap->cachedNodeStates[localNodeIndex] = savedNodeState;
        SaveData_SetFlag(nodeIndex + 0x58d, 0);
        return;
    default:
        break;
    }

    if (savedNodeState != gWorldMap->cachedNodeStates[localNodeIndex]) {
        if (savedNodeState == 0) {
            if (nodeEntry->stateEffectPhase == 0) {
                nodeEntry->removalState = 1;
                nodeEntry->stateEffectCountdown = 0x3c;
                nodeEntry->stateEffectPhase = 1;
                EfxCommon_StartCachedInstanceSequenceFromByteId(gWorldMap->nodeStateEffectSlots[localNodeIndex]->effectHandle, 2);
                if (*stateChangeSoundPlayed == 0) {
                    WorldMap_PlaySound(0x8004);
                    *stateChangeSoundPlayed = 1;
                }
                return;
            }
            if (nodeEntry->stateEffectCountdown != 0) {
                if (nodeEntry->stateEffectCountdownEnabled != 0) {
                    nodeEntry->stateEffectCountdown = nodeEntry->stateEffectCountdown - 1;
                }
                return;
            }
            nodeEntry->stateEffectPhase = 0;
            nodeEntry->removalState = 0;
            WorldMap_ReleaseNodeStateEffect(localNodeIndex);
            return;
        }

        if (nonzeroStateUpdatesEnabled == 0) return;
        WorldMap_ReleaseNodeStateEffect(localNodeIndex);
        {
            WorldMapNodeStateEffectSlotPrefixView *newEffectSlot = WorldMap_AllocateEffectSlot();
            gWorldMap->nodeStateEffectSlots[localNodeIndex] = newEffectSlot;
            newEffectSlot->scale = 0x1000;
            newEffectSlot->transformMode = 1;
            newEffectSlot->positionX = nodeEntry->baseMapX << 12;
            newEffectSlot->positionY = nodeEntry->baseMapY << 12;
            newEffectSlot->verticalOffset = 0;
            switch (savedNodeState) {
            case 2:
            case 3:
            case 0xc:
            case 0xd:
                newEffectSlot->depth = nodeEntry->f28;
                break;
            default:
                newEffectSlot->depth = nodeEntry->f2c;
                break;
            }
            newEffectSlot->spriteAlphaMultiplier = 0x1f;
            newEffectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(savedNodeState, &newEffectSlot->transformMatrix[0], &newEffectSlot->spriteAlphaMultiplier);
            {
                s32 initialStateEffectCountdown;
                if (SaveData_GetFlag(nodeIndex + 0x58d) != 0) {
                    initialStateEffectCountdown = 0x1e;
                } else {
                    EfxCommon_StartCachedInstanceSequenceFromByteId(newEffectSlot->effectHandle, 1);
                    initialStateEffectCountdown = 0;
                }
                nodeEntry->stateEffectCountdown = initialStateEffectCountdown;
            }
            nodeEntry->stateEffectPhase = 0;
            gWorldMap->cachedNodeStates[localNodeIndex] = savedNodeState;
        }
        return;
    }
    if (savedNodeState == 0 || nonzeroStateUpdatesEnabled == 0) return;
    if (SaveData_GetFlag(nodeIndex + 0x58d) == 0) return;
    if (FLG8391 == 0) return;
    if (nodeEntry->stateEffectCountdown != 0) {
        if (nodeEntry->stateEffectCountdownEnabled != 0) {
            nodeEntry->stateEffectCountdown = nodeEntry->stateEffectCountdown - 1;
        }
        return;
    }
    switch (nodeEntry->stateEffectPhase) {
    case 0:
        EfxCommon_StartCachedInstanceSequenceFromByteId(gWorldMap->nodeStateEffectSlots[localNodeIndex]->effectHandle, 3);
        nodeEntry->stateEffectPhase = 1;
        nodeEntry->stateEffectCountdown = 0x3c;
        if (*pendingStateSoundPlayed == 0) {
            WorldMap_PlaySound(0x8003);
            *pendingStateSoundPlayed = 1;
        }
        break;
    case 1:
        SaveData_SetFlag(nodeIndex + 0x58d, 0);
        nodeEntry->stateEffectPhase = 0;
        break;
    }
}
