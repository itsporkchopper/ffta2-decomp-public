#include "types.h"

typedef struct { u8 type : 4; u8 state : 3; u8 f0b7 : 1; u8 b1; u8 b2; u8 b3; } St;
extern struct { u8 n; } gMenuWidgetDeferredCountdownEntryCount;
extern u16 gMenuWidgetDeferredCountdownEntryIds[];
extern struct { u16 h0; u16 h2; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;

extern St *MenuWidget_GetSavedEntryRecord(u32);
extern s32 SystemData_GetTable(s32);
extern void *SystemData_GetMenuEntryDefinition(u32);
extern void SaveData_PackSceneEntryParameters(void *, void *);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
extern void MenuWidget_TransitionEntryState(u32, s32, void *);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(St *);
extern s32 MenuWidget_HasEntryResultCodeTwoOrThree(St *);
extern void MenuWidget_ApplyPackedEntryGroupSaveOperations(void *, s32);
extern void SaveData_SetFlag(u32, s32);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 MenuWidget_ApplyEntryGroupResult(u32 id, u16 *list, s32 flag)
{
    u16 loc[0x12];
    u16 buf[8];
    St *st;
    s32 i;
    s32 go;
    u8 n;
    u32 t;

    st = MenuWidget_GetSavedEntryRecord(id);
    go = 1;
    if (st->type != 3) {
        return 0;
    }
    i = 0;
    goto c1;
b1:
    if (id == gMenuWidgetDeferredCountdownEntryIds[i]) {
        return 0;
    }
    i++;
c1:
    if (i < gMenuWidgetDeferredCountdownEntryCount.n) goto b1;
    if (list == 0) {
        if (SystemData_GetTable(0xb) == 0) {
            return 0;
        }
        SaveData_PackSceneEntryParameters(loc, SystemData_GetMenuEntryDefinition(id));
        list = loc;
    }
    if (list[0] != 0) {
        n = 0;
        i = 0;
        goto c2;
b2:
        t = list[i];
        if (t == 0) {
            goto e2;
        }
        buf[n] = t;
        n++;
        i++;
c2:
        if (i < 8) goto b2;
e2:
        if ((((u8 *)list)[0x21] & 8) && id != list[0]) {
            go = 0;
        }
    } else {
        buf[0] = id;
        n = 1;
    }
    if (go != 0) {
        MenuWidget_UpdateEntryMappedFlagsAndBytes(id, st->b3, 0);
    }
    MenuWidget_TransitionEntryState(id, 0xa, list);
    gMenuWidgetEntryResultCountersAndLastEntryId.h4 = id;
    st->state = (u8)(flag != 0 ? 2 : 4);
    go = 0;
    i = 0;
    goto c3;
b3:
    st = MenuWidget_GetSavedEntryRecord(buf[i]);
    if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(st) == 0) {
        go = 1;
    } else if (MenuWidget_HasEntryResultCodeTwoOrThree(st) == 0) {
        flag = 0;
    }
    i++;
c3:
    if (i < n) goto b3;
    if (flag != 0) {
        if (go != 0) {
            return 1;
        }
    } else {
        i = 0;
        goto c4;
b4:
        t = buf[i];
        st = MenuWidget_GetSavedEntryRecord(t);
        if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(st) == 0) {
            go = 1;
            if ((((u8 *)list)[0x21] & 8) && list[0] != t) {
                go = 0;
            }
            if (go != 0) {
                MenuWidget_UpdateEntryMappedFlagsAndBytes(t, st->b3, 0);
            }
            MenuWidget_TransitionEntryState(t, 0xb, list);
            st->state = 4;
        }
        i++;
c4:
        if (i < n) goto b4;
    }
    if (n == 1) {
        MenuWidget_TransitionEntryState(buf[0], 5, list);
    }
    MenuWidget_ApplyPackedEntryGroupSaveOperations(list, flag);
    if (flag != 0) {
        i = 0;
        goto c5;
b5:
        SaveData_SetFlag((u16)(buf[i] + 0x2e0), 1);
        i++;
c5:
        if (i < n) goto b5;
    }
    return 1;
}
