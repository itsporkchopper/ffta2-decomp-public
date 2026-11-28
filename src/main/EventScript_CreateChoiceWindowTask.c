#include "types.h"

typedef struct { u8 pad[0x10]; u16 messageIndex; u8 placementMode, faceTextureEnabled, textAdvanceInputSuppressed; } EventChoiceWindowStatePrefixView;
typedef struct { u32 f0; u32 f4; EventChoiceWindowStatePrefixView *context; } EventChoiceWindowTaskPrefixView;
typedef struct { u8 pad[0xa]; u16 fa; } EventChoiceUnitFlagPrefixView;
typedef struct { u8 pad[4]; s16 **f4; } EventChoiceParentContextPrefixView;

extern EventChoiceWindowTaskPrefixView *EventScript_CreateTask(s32, s32, s32, void *);
extern void EventScript_UpdateChoiceWindowTask(void);
extern s32 UnitData_GetProperty(u8, u8, s32);
extern void EventScript_EnsureChoiceFaceTexture(s32, s32);
extern EventChoiceUnitFlagPrefixView *Unit_ResolveSelector(u8);
extern s32 Unit_GetProperty(void *, s32);
extern void UnitRoster_ClearSelectionPreferenceMarks(void);
extern s32 Unit_GetDirection(void *);
extern s32 Unit_GetDataProperty(void *, s32);

static inline BOOL zero6(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL bit8(void *unit, s32 propertyMask)
{
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}

EventChoiceWindowTaskPrefixView *EventScript_CreateChoiceWindowTask(EventChoiceParentContextPrefixView *parentContext, u8 *command, s32 useTemplateUnitData)
{
    EventChoiceWindowTaskPrefixView *task;
    EventChoiceWindowStatePrefixView *choiceWindowContext;
    task = EventScript_CreateTask(0x18, (s32)EventScript_UpdateChoiceWindowTask, **(s16 **)((u8 *)parentContext + 4), parentContext);
    choiceWindowContext = task->context;
    choiceWindowContext->messageIndex = command[2] | (command[3] << 8);
    if (useTemplateUnitData != 0) {
        s32 faceResourceId;
        choiceWindowContext->placementMode = command[6] & 0xf;
        choiceWindowContext->faceTextureEnabled = (command[6] >> 4) & 1;
        faceResourceId = UnitData_GetProperty(command[4], command[5], (((command[6] >> 5) & 3) == 1) ? 0x50 : 0x4f);
        if (choiceWindowContext->faceTextureEnabled != 0) {
            if (faceResourceId == 0) choiceWindowContext->faceTextureEnabled = 0;
        }
        if (choiceWindowContext->faceTextureEnabled != 0) {
            EventScript_EnsureChoiceFaceTexture(faceResourceId, (choiceWindowContext->placementMode & 1) != 0);
        }
    } else {
        EventChoiceUnitFlagPrefixView *resolvedUnit;
        u8 faceResourceVariantIndex;
        choiceWindowContext->placementMode = command[5] & 0xf;
        choiceWindowContext->faceTextureEnabled = (command[5] >> 4) & 1;
        choiceWindowContext->textAdvanceInputSuppressed = (command[5] >> 5) & 1;
        resolvedUnit = Unit_ResolveSelector(command[4]);
        faceResourceVariantIndex = bit8(resolvedUnit, 1);
        if (command[4] >= 0xf8) {
            s32 r7 = 0;
            s32 r8 = 0;
            if (!bit8(resolvedUnit, 1)) {
                if (!bit8(resolvedUnit, 4)) r8 = 1;
            }
            if (r8 != 0) {
                if (!bit8(resolvedUnit, 0x20)) r7 = 1;
            }
            if (r7 != 0) {
                UnitRoster_ClearSelectionPreferenceMarks();
                resolvedUnit->fa |= 2;
            }
        }
        if ((command[5] >> 7) & 1) faceResourceVariantIndex = (command[5] >> 6) & 1;
        if (choiceWindowContext->placementMode == 0xf) {
            if (zero6(resolvedUnit)) goto one;
            switch (Unit_GetDirection(resolvedUnit)) {
            case 0: choiceWindowContext->placementMode = 1; break;
            case 2: choiceWindowContext->placementMode = 0; break;
            case 3: choiceWindowContext->placementMode = 2; break;
            case 1: choiceWindowContext->placementMode = 3; break;
            default: choiceWindowContext->placementMode = 1; break;
            }
            goto done;
        one:
            choiceWindowContext->placementMode = 1;
        done:;
        }
        if (choiceWindowContext->faceTextureEnabled != 0) {
            if (Unit_GetDataProperty(resolvedUnit, faceResourceVariantIndex ? 0x50 : 0x4f) == 0) choiceWindowContext->faceTextureEnabled = 0;
        }
        if (choiceWindowContext->faceTextureEnabled != 0) {
            EventScript_EnsureChoiceFaceTexture(Unit_GetDataProperty(resolvedUnit, faceResourceVariantIndex ? 0x50 : 0x4f), (choiceWindowContext->placementMode & 1) != 0);
        }
    }
    return task;
}
