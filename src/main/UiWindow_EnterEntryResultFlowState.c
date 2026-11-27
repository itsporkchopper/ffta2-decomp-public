#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
} Fl;

typedef struct {
    u32 b0 : 1;
} FlU;

typedef struct {
    u8 pad[0x7c];
    u8 st;
    u8 cnt;
    u8 b7e;
    u8 b7f;
    u16 arr[10];
    s32 f94;
    u16 h98;
    u16 h9a;
    u8 b9c;
    u8 pad9d[3];
    FlU fa0;
    Fl fl;
    s32 fa8;
    s32 fac;
    s32 fb0;
    s32 fb4;
} W;

typedef struct {
    u8 pad[0x2b];
    u8 b2b;
    u8 pad2c[0x32];
    u8 b5e;
} X;

extern const u16 gUiWindowEntryResultInitialTextExcludedEntryIds[];
extern const char gUiWindowInitialEntryResultsLayoutKeyStorage[];
extern const char gUiWindowEntryResultGrowthLayoutKeyStorage[];
extern const char gUiWindowFinalEntryResultsLayoutKeyStorage[];
extern s32 UiWindow_BuildEntryResultGroupSelection(W *, s32);
extern void MenuWidget_AdvanceEntryResultPresentationState(u16);
extern s32 MenuWidget_GetSavedEntryResultCode(u16);
extern s32 UiWindow_SelectGroupedResultEntry(u16);
extern s32 UiWindow_SelectEntryResultUnit(u32, s32);
extern s32 UiWindow_CreateSegmentedTextSequenceHost(s32, u16 *, s32);
extern s32 ResourceLoad_GetFilePayloadByKey(s32, const char *);
extern s32 UiWindow_CreateEntryResultsList(u16, s32, s32);
extern void MenuWidget_ApplyEntryGroupStateSaveOperationsThunk(u16);
extern X *SystemData_GetMenuEntryDefinition(u16);
extern u16 *SystemData_GetEntryResourceRecord(u16);
extern s32 UiWindow_CreateEntryUnitGrowthResultsWindow(u16, s32, s32, s32, s32, s32);
extern s32 MenuWidget_CollectFilteredEntryIdsThunk(s32, u16 *, s32);
extern void MenuWidget_ApplyEntryGroupResultCountdown(u16);

void UiWindow_EnterEntryResultFlowState(W *self, s32 st)
{
    if (self->st == st) {
        return;
    }
    switch (st) {
    case 2: {
        s32 i;
        self->fa0.b0 = 0;
        if (UiWindow_BuildEntryResultGroupSelection(self, 0) == 0) {
            break;
        }
        i = 0;
        goto c2;
    b2:
        MenuWidget_AdvanceEntryResultPresentationState(self->arr[i]);
        i++;
    c2:
        if (i < self->b7f) goto b2;
        break;
    }
    case 3: {
        s32 t;
        s32 v;
        u32 i;
        s32 r2;
        self->h9a = self->arr[self->b7e];
        self->b9c = MenuWidget_GetSavedEntryResultCode(self->h9a);
        if (self->fl.b2 != 0) {
            t = UiWindow_SelectGroupedResultEntry(self->h98);
            if (t == 0xffff) {
                t = self->h9a;
            }
        } else {
            t = self->h9a;
        }
        r2 = UiWindow_SelectEntryResultUnit(t, 0);
        if (self->fl.b0 == 0) goto z3;
        if (self->fl.b2 == 0) goto nz3;
    z3:
        v = 0;
        goto e3;
    nz3:
        if (self->b7e == self->b7f - 1) {
            if (self->fl.b1 != 0) {
                v = 3;
            } else {
                v = 1;
            }
        } else {
            v = 1;
        }
    e3:
        i = 0;
        goto c3;
    b3:
        if (self->h9a == gUiWindowEntryResultInitialTextExcludedEntryIds[i]) goto d3;
        i++;
    c3:
        if (i < 1) goto b3;
    d3:
        if (i < 1) {
            self->fa8 = 0;
            break;
        }
        self->fa8 = UiWindow_CreateSegmentedTextSequenceHost(v, &self->h98, r2);
        break;
    }
    case 5:
        self->fac = UiWindow_CreateEntryResultsList(self->h98, 0, ResourceLoad_GetFilePayloadByKey(self->fb4, gUiWindowInitialEntryResultsLayoutKeyStorage));
        break;
    case 7:
        self->fa0.b0 = 1;
        self->f94 = 0;
        *(u32 *)&self->fl &= ~8;
        if (UiWindow_BuildEntryResultGroupSelection(self, 1) != 0) {
            MenuWidget_ApplyEntryGroupStateSaveOperationsThunk(self->h98);
        }
        break;
    case 8:
        self->fa8 = UiWindow_CreateSegmentedTextSequenceHost(4, &self->h98, 0);
        self->cnt = 10;
        break;
    case 9:
        self->h9a = self->arr[self->b7e];
        self->b9c = MenuWidget_GetSavedEntryResultCode(self->h9a);
        self->f94 = UiWindow_SelectEntryResultUnit(self->h9a, 1);
        self->fa8 = UiWindow_CreateSegmentedTextSequenceHost(1, &self->h98, self->f94);
        break;
    case 10: {
        u16 h = self->arr[self->b7e];
        X *x = SystemData_GetMenuEntryDefinition(h);
        u16 *p = SystemData_GetEntryResourceRecord(h);
        s32 b = x->b5e;
        s32 s = ResourceLoad_GetFilePayloadByKey(self->fb4, gUiWindowEntryResultGrowthLayoutKeyStorage);
        self->fb0 = UiWindow_CreateEntryUnitGrowthResultsWindow(h, *p, 0, b, 1, s);
        break;
    }
    case 12:
        self->fa8 = UiWindow_CreateSegmentedTextSequenceHost(2, &self->h98, self->f94);
        break;
    case 13:
        self->fac = UiWindow_CreateEntryResultsList(self->h98, 1, ResourceLoad_GetFilePayloadByKey(self->fb4, gUiWindowFinalEntryResultsLayoutKeyStorage));
        break;
    case 14:
        if (SystemData_GetMenuEntryDefinition(self->h98)->b2b != 0) {
            *(u32 *)&self->fl |= 8;
            self->cnt = 10;
        }
        break;
    case 15:
        self->fa8 = UiWindow_CreateSegmentedTextSequenceHost(6, &self->h98, 0);
        break;
    case 17:
        self->b7f = MenuWidget_CollectFilteredEntryIdsThunk(0x200, &self->h98, 1);
        break;
    case 18:
        self->fa8 = UiWindow_CreateSegmentedTextSequenceHost(5, &self->h98, 0);
        MenuWidget_ApplyEntryGroupResultCountdown(self->h98);
        break;
    case 20:
        break;
    }
    self->st = st;
}
