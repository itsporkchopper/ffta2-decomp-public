#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } TaskContextAccess;

typedef struct {
    u32 summaryPresent;
    u8 pad4[0x24];
} SaveSlotPresenceAccess;

typedef struct {
    u8 pad0[0x80];
    u8 o80[4];
} SaveMenuWindowAccess;

typedef struct {
    u8 pad0[4];
    SaveMenuWindowAccess *windowObject;
    u8 pad8[0x20 - 8];
    s32 selectedSlotIndex;
    u8 pad24[0x1ec - 0x24];
    SaveSlotPresenceAccess e[1];
} SaveMenuSelectionAccess;

extern SaveMenuSelectionAccess *gSaveMenu;

extern void Pad_ClearPressed(void);
extern void HitRects_Register(void *a);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *a, u32 b, u32 c, u32 d);
extern s32 HitRects_HasOtherHitAt(void *a, u32 b, u32 c);
extern void Sound_PlayMenuEffect(s32 a);
extern s32 UiTextPanel_GetTouchStateById(s32 a);
extern void SaveMenu_SetOperationStatus(s32 a);
extern void HitRects_Unregister(void *a);

#pragma opt_propagation off
s32 SaveMenu_SelectSlot(TaskContextAccess *taskContext, s32 mode, s32 sel)
{
    s32 touchConfirmSlot = sel;
    SaveMenuWindowAccess *windowObject = gSaveMenu->windowObject;
    u32 keys;
    u32 touchFlags;
    s32 hitIndex;
    s32 otherHit;
    u8 touchPosition[2];

    gSaveMenu->selectedSlotIndex = touchConfirmSlot;
    Pad_ClearPressed();
    HitRects_Register(windowObject->o80);
    for (;;) {
        keys = Pad_GetPressed();
        touchFlags = Touch_GetFlags();
        if (touchFlags != 0 && Touch_GetPos(&touchPosition[1], &touchPosition[0])) {
            if (touchFlags & 1) {
                hitIndex = HitRects_FindAt(windowObject->o80, touchPosition[1], touchPosition[0], 1);
                otherHit = HitRects_HasOtherHitAt(windowObject->o80, touchPosition[1], touchPosition[0]);
                if (hitIndex != -1 && otherHit == 0) {
                    sel = hitIndex;
                }
                if (gSaveMenu->selectedSlotIndex != sel) {
                    touchConfirmSlot = -1;
                    keys = 0;
                    Sound_PlayMenuEffect(8);
                }
            } else if (touchFlags & 2) {
                hitIndex = HitRects_FindAt(windowObject->o80, touchPosition[1], touchPosition[0], 1);
                if (UiTextPanel_GetTouchStateById(1) == 3) {
                    keys = 2;
                } else if (hitIndex != -1 && hitIndex != touchConfirmSlot) {
                    sel = hitIndex;
                    touchConfirmSlot = hitIndex;
                    keys = 0;
                } else if (hitIndex != -1) {
                    keys = 1;
                }
            }
        }
        if (keys & 0x40) {
            sel--;
            if (sel < 0) sel = 1;
            Sound_PlayMenuEffect(8);
        }
        if (keys & 0x80) {
            sel++;
            if (sel > 1) sel = 0;
            Sound_PlayMenuEffect(8);
        }
        gSaveMenu->selectedSlotIndex = sel;
        if (keys & 1) {
            if (mode == 1) break;
            if (gSaveMenu->e[sel].summaryPresent != 0) {
                Sound_PlayMenuEffect(1);
                break;
            }
            Sound_PlayMenuEffect(0xa);
        }
        if (keys & 2) {
            sel = -1;
            Sound_PlayMenuEffect(4);
            SaveMenu_SetOperationStatus(3);
            break;
        }
        taskContext->cb(1);
    }
    HitRects_Unregister(windowObject->o80);
    return sel;
}

#pragma opt_propagation reset
