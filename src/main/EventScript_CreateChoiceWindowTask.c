#include "event_script_context.h"
#include "event_script_task.h"
#include "unit.h"

typedef struct { u8 pad[0x10]; u16 messageIndex; u8 placementMode, faceTextureEnabled, textAdvanceInputSuppressed; } EventChoiceWindowStatePrefixView;

extern void EventScript_UpdateChoiceWindowTask(TaskRecord *task);
extern s32 UnitData_GetProperty(u8, u8, s32);
extern void EventScript_EnsureChoiceFaceTexture(s32, s32);
extern Unit *Unit_ResolveSelector(u8);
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

TaskRecord *EventScript_CreateChoiceWindowTask(struct EventScriptContext *eventContext, u8 *command, s32 useTemplateUnitData)
{
    TaskRecord *task;
    EventChoiceWindowStatePrefixView *choiceWindowContext;
    task = EventScript_CreateTask(0x18, EventScript_UpdateChoiceWindowTask, eventContext->task->id, eventContext);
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
        Unit *resolvedUnit;
        u8 faceResourceVariantIndex;
        choiceWindowContext->placementMode = command[5] & 0xf;
        choiceWindowContext->faceTextureEnabled = (command[5] >> 4) & 1;
        choiceWindowContext->textAdvanceInputSuppressed = (command[5] >> 5) & 1;
        resolvedUnit = Unit_ResolveSelector(command[4]);
        faceResourceVariantIndex = bit8(resolvedUnit, 1);
        if (command[4] >= 0xf8) {
            s32 unitFlagsBits0And2And5Clear = 0;
            s32 unitFlagsBits0And2Clear = 0;
            if (!bit8(resolvedUnit, 1)) {
                if (!bit8(resolvedUnit, 4)) unitFlagsBits0And2Clear = 1;
            }
            if (unitFlagsBits0And2Clear != 0) {
                if (!bit8(resolvedUnit, 0x20)) unitFlagsBits0And2And5Clear = 1;
            }
            if (unitFlagsBits0And2And5Clear != 0) {
                UnitRoster_ClearSelectionPreferenceMarks();
                resolvedUnit->flags |= 2;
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
