#include "types.h"

typedef struct ClanPubStateAccess {
    u8 pad0[0x7c];
    u8 state;
    u8 f7d;
    u8 eventKind;
    u8 delayCounter;
    u16 id;
    u8 count;
    u8 idx;
    u8 f84;
    u8 pad85[0x8c - 0x85];
    u16 ids[10];
    u8 pada0[0xa4 - 0xa0];
    u32 fa4;
    s32 b0 : 1;
    s32 alternateCloseResult : 1;
    s32 closed : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 refreshWorkingEntryPending : 1;
    s32 b8 : 1;
    s32 padaa : 23;
    u8 padac[0x2c0 - 0xac];
    u32 f2c0;
    u32 f2c4;
    u32 f2c8;
    u32 f2cc;
    u32 f2d0;
} ClanPubStateAccess;

typedef struct ClanPubWidgetEventAccess { u8 kind; u8 p; u16 value; } ClanPubWidgetEventAccess;

extern ClanPubStateAccess *gClanPubWindow;

extern BOOL MenuWidget_IsReady(u32 a);
extern void EventScript_SetSceneMode(u32 a);
extern BOOL EventScript_TryChangeSceneModeFourteenToNine(void);
extern void ClanPub_SuspendMapCursor(ClanPubStateAccess *a);
extern void ClanPub_ClearListedEntryUnitAssignments(ClanPubStateAccess *a, u32 b);
extern BOOL SaveData_GetFlag(u32 a);
extern void SaveData_SetFlag(u32 a, u32 b);
extern BOOL ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(ClanPubStateAccess *a);
extern void ClanPub_UpdateUnitStripScrollingEnabled(ClanPubStateAccess *a, u32 b);
extern BOOL MenuWidget_TryReadContentSelectionResult(u32 a, ClanPubWidgetEventAccess *b);
extern void ClanPub_HandleUnitScrollInput(ClanPubStateAccess *a);
extern void MenuWidget_SetInteractionEnabled(u32 a, u32 b);
extern void ClanPub_RequestSelectedEntryUnitSelection(ClanPubStateAccess *a);
extern void ClanPub_UpdateSelectedEntryUnitStripFlags(ClanPubStateAccess *a);
extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 a);
extern u32 ClanPub_GetAdjustedRosterCount(ClanPubStateAccess *a, s32 i);
extern BOOL UiWindow_IsRequestComplete(u32 a);
extern void UiWindow_DestroyRequest(u32 a);
extern void ClanPub_ApplyEntryEvaluationResults(ClanPubStateAccess *a);
extern u32 MenuWidget_DestroyIfClosed(u32 a);
extern BOOL ResourceLoad_PollEntryDataPairLoads(void);
extern BOOL UnitSelection_IsIdle(void);
extern void MenuWidget_SetListHitTestEnabled(u32 a, u32 b);
extern u32 MenuWidget_CreateMessageRequestHost(u32 a);
extern BOOL EventScript_GetSceneMode(void);
extern BOOL Graphics_IsLastRequestedScreenFadeComplete(void);
extern void UiObj_HideTree(ClanPubStateAccess *a);

u32 ClanPub_ProcessState(ClanPubStateAccess *window)
{
    ClanPubWidgetEventAccess event;
    u32 next;
    u32 entryChecksPassed;
    u32 eventKind;
    switch (window->state) {
    case 2:
        if (MenuWidget_IsReady(window->f2c4) == 0) {
            break;
        }
        if (window->b5 == 0) {
            EventScript_SetSceneMode(0xc);
        }
        return window->b4 != 0 ? 9 : 4;
    case 3:
        if (EventScript_TryChangeSceneModeFourteenToNine() == 0) {
            break;
        }
        ClanPub_SuspendMapCursor(window);
        gClanPubWindow->alternateCloseResult = 1;
        ClanPub_ClearListedEntryUnitAssignments(window, 0);
        return 0xf;
    case 4:
        if (MenuWidget_IsReady(window->f2c8) == 0) {
            break;
        }
        if (SaveData_GetFlag(0x7a1) == 0) {
            window->f7d = 1;
            SaveData_SetFlag(0x7a1, 1);
            return 0xc;
        }
        if (SaveData_GetFlag(0x7a3) == 0 && ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(window) != 0) {
            window->f7d = 3;
            SaveData_SetFlag(0x7a3, 1);
            return 0xc;
        }
        return 5;
    case 5:
        if (MenuWidget_IsReady(window->f2c8) == 0) {
            break;
        }
        ClanPub_UpdateUnitStripScrollingEnabled(window, 1);
        if (MenuWidget_TryReadContentSelectionResult(window->f2c8, &event) == 0) {
            ClanPub_HandleUnitScrollInput(window);
            break;
        }
        eventKind = event.kind;
        window->eventKind = eventKind;
        switch (eventKind) {
        case 1:
        case 2:
            MenuWidget_SetInteractionEnabled(window->f2c8, 0);
            window->b3 = 0;
            return 6;
        case 6:
            window->idx = event.value;
            ClanPub_RequestSelectedEntryUnitSelection(window);
            ClanPub_UpdateSelectedEntryUnitStripFlags(window);
            break;
        case 7:
            window->idx = event.value;
            entryChecksPassed = 1;
            MenuWidget_SetInteractionEnabled(window->f2c8, 0);
            window->b3 = 0;
            if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(window->ids[window->idx]) != 0) {
                entryChecksPassed = 0;
            } else if (ClanPub_GetAdjustedRosterCount(window, window->idx) == 0) {
                entryChecksPassed = 0;
            }
            return entryChecksPassed != 0 ? 8 : 6;
        }
        break;
    case 6:
        if (window->f2d0 == 0) {
            break;
        }
        if (UiWindow_IsRequestComplete(window->f2d0) == 0) {
            break;
        }
        UiWindow_DestroyRequest(window->f2d0);
        window->f2d0 = 0;
        switch (window->eventKind) {
        case 1:
            if (window->b6 != 0) {
                ClanPub_ApplyEntryEvaluationResults(window);
                return 0xe;
            }
            if (ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(window) != 0) {
                if (window->fa4 == 0) {
                    window->b6 = 1;
                    window->delayCounter = 0xa;
                    return 7;
                }
            }
            break;
        case 2:
            if (window->fa4 == 0) {
                ClanPub_ClearListedEntryUnitAssignments(window, 1);
                return 0xe;
            }
            break;
        case 7:
            break;
        }
        MenuWidget_SetInteractionEnabled(window->f2c8, 1);
        return 5;
    case 7:
        if (window->delayCounter != 0) {
            window->delayCounter--;
        }
        if (window->delayCounter == 0 && window->eventKind == 1) {
            if (window->b6 != 0) {
                return 6;
            }
        }
        break;
    case 8:
        window->f2c8 = MenuWidget_DestroyIfClosed(window->f2c8);
        if (window->f2c8 == 0) {
            return 0xa;
        }
        break;
    case 9:
        if (window->b8 != 0) {
            return 0xa;
        }
        break;
    case 10:
        if (window->b0 != 0) {
            if (ResourceLoad_PollEntryDataPairLoads() == 0) {
                break;
            }
        }
        if (MenuWidget_IsReady(window->f2c0) == 0) {
            break;
        }
        if (SaveData_GetFlag(0x7a2) != 0) {
            return 3;
        }
        window->f7d = 2;
        SaveData_SetFlag(0x7a2, 1);
        return 0xc;
    case 11:
        window->f2c0 = MenuWidget_DestroyIfClosed(window->f2c0);
        if (window->f2c0 == 0) {
            return window->alternateCloseResult != 0 ? 0xf : 4;
        }
        break;
    case 12:
        next = 0xffff;
        switch (window->f7d) {
        case 1:
            if (window->b5 != 0) {
                if (window->delayCounter == 0) {
                    goto set7;
                }
                window->delayCounter--;
                goto end12;
            }
            if (UnitSelection_IsIdle() == 0) {
                goto end12;
            }
set7:
            next = 0xb007;
            goto end12;
        case 2:
            if (window->delayCounter != 0) {
                window->delayCounter--;
            } else {
                next = 0xb008;
            }
            break;
        case 3:
            if (window->delayCounter != 0) {
                window->delayCounter--;
            } else {
                next = 0xb009;
            }
            break;
        }
end12:
        if (next != 0xffff) {
            if (window->f2c8 != 0) {
                MenuWidget_SetListHitTestEnabled(window->f2c8, 0);
            }
            window->f2cc = MenuWidget_CreateMessageRequestHost(next);
            return 0xd;
        }
        break;
    case 13:
        window->f2cc = MenuWidget_DestroyIfClosed(window->f2cc);
        if (window->f2cc == 0) {
            if (window->f2c8 != 0) {
                MenuWidget_SetListHitTestEnabled(window->f2c8, 1);
            }
            switch (window->f7d) {
            case 1:
                MenuWidget_SetInteractionEnabled(window->f2c8, 1);
                return 5;
            case 2:
                return 3;
            case 3:
                MenuWidget_SetInteractionEnabled(window->f2c8, 1);
                return 5;
            }
        }
        break;
    case 14:
        if (EventScript_GetSceneMode() != 0) {
            if (window->b5 == 0) {
                break;
            }
        }
        return 0xf;
    case 15:
        window->f2c0 = MenuWidget_DestroyIfClosed(window->f2c0);
        window->f2c8 = MenuWidget_DestroyIfClosed(window->f2c8);
        window->f2c4 = MenuWidget_DestroyIfClosed(window->f2c4);
        if (Graphics_IsLastRequestedScreenFadeComplete() == 0) {
            break;
        }
        if (window->f2c0 == 0 && window->f2c8 == 0 && window->f2c4 == 0) {
            UiObj_HideTree(window);
        }
        break;
    }
    return 0;
}
