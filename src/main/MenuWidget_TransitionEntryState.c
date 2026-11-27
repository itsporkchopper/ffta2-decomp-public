#include "types.h"
typedef struct { u8 st : 4; u8 m : 4; u8 b1; u8 b2; } R;
typedef struct { u8 p[0x21]; u8 b21; } P;
typedef struct { u16 h0, h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
typedef struct { u8 p[0x90]; u16 h90; } G;
typedef struct { u8 p[0x3390]; u16 h3390; } G2;
extern s16 gMenuWidgetEntryStateOrderCache[];
extern u8 gMenuWidgetEntryOrderCompactionPending[];
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern void MenuWidget_CompactSavedEntryStateOrders(u32 i);
extern void MenuWidget_DecrementSavedEntryStateOrders(u32 i);
extern s32 MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(R *r);
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);
extern s32 MenuWidget_IsEntryStateFour(R *r);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(R *r);
extern s32 MenuWidget_MatchesEntryFilter(u32 a, u32 id, u32 b, P *p);
extern u8 *SaveData_GetMainBlock(void);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
extern void MenuWidget_GetEntryResultValues(u32 id, void *buf, u32 n);
extern s32 MenuWidget_HasEntryResultValues(void *buf);
void MenuWidget_TransitionEntryState(u32 id, u32 state, P *p)
{
    W w;
    R *r;
    s32 v, a, n;
    u8 buf[0x20];
    u32 i, cur;
    r = MenuWidget_GetSavedEntryRecord(id);
    v = -1;
    i = 5;
    if (state >= 0xf) return;
    cur = r->st;
    if (cur == state) return;
    switch (state) {
    case 2:
        i = 0;
        break;
    case 3:
        if (cur != 7) i = 1;
        break;
    case 7:
        if (cur != 3) i = 1;
        break;
    case 8:
        i = 2;
        break;
    case 9:
        i = 3;
        break;
    }
    if (i != 5) {
        if (gMenuWidgetEntryStateOrderCache[i] == -1) MenuWidget_CompactSavedEntryStateOrders(i);
        v = gMenuWidgetEntryStateOrderCache[i];
    }
    if (v != -1) {
        v = v + 1;
        if (v > 0xff) {
            MenuWidget_DecrementSavedEntryStateOrders(i);
            v = 0xff;
        }
        r->b2 = v;
        gMenuWidgetEntryStateOrderCache[i] = v;
        gMenuWidgetEntryOrderCompactionPending[i] = 1;
    }
    a = MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(r);
    *(u8 *)r = (*(u8 *)r & ~0xf) | (state & 0xf);
    if (MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(r) != 0 || a != 0) MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
    if (MenuWidget_IsEntryStateFour(r) != 0) {
        if ((a = MenuWidget_MatchesEntryFilter(0x200, id, 0, p)) == 0) return;
        { u8 *g = SaveData_GetMainBlock(); *(u16 *)(g + 0x3390) |= 0x2000; return; }
    }
    if ((a = MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(r)) == 0) return;
    if ((a = MenuWidget_MatchesEntryFilter(0x19c00, id, 1, p)) == 0) return;
    n = 0;
    if (p != 0) {
        if (p->b21 & 1) n = 1;
    } else {
        MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
        MenuWidget_GetEntryResultValues(w.h2, buf, 1);
        if (MenuWidget_HasEntryResultValues(buf) == 0) n = 1;
    }
    if (n != 0) {
        u8 *g = SaveData_GetMainBlock(); *(u16 *)(g + 0x3390) |= 0x4000; return;
    } else {
        u8 *g = SaveData_GetMainBlock(); *(u16 *)(g + 0x3390) |= 0x8000; return;
    }
}
