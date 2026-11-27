#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
} E;

typedef struct {
    u8 pad[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 pad78 : 24;
    s32 f7c;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    u32 padbits : 27;
    u8 f84;
    u8 f85;
    u8 f86;
    u8 f87;
    u8 f88;
    u8 pad89;
    s16 f8a;
    u32 f8c;
    u8 f90;
    u8 pad91[0x98 - 0x91];
    u8 f98[0x1dc - 0x98];
    E *arr[7];
    u32 f1f8;
    u32 f1fc;
    void *f200;
} O;

extern O *gNameEntryWindow;
extern u8 gNameEntryResourceLoadDescriptors[];
extern u8 gNameEntryResourceLookupName[];

extern void *ResourceLoad_Start(void *, u32, void *);
extern void Text_SelectFontPaletteOneWithWindowOverride(void);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void);
extern void *ResourceLoad_GetFilePayloadByKey(void *, void *);
extern void HitRects_Init(void *);
extern void *NameEntry_CreateLayout0Window(u32, void *);
extern void *NameEntry_CreateModeTextWindow(u32, void *);
extern void *NameEntry_CreateKeyboardWindow(u32, u32, u32, s32, s32, void *, void *);
extern void *NameEntry_CreateLayout10Window(u32, void *);
extern void *NameEntry_CreateLayoutSelectorWindow(u32, u32, s32, void *, void *);
extern void *NameEntry_CreateActionWindow(u32, u32, s32, void *, void *);
extern void *NameEntry_CreateTextSlotsWindow(u32, void *, void *);
extern void Sound_PlayMenuEffect(u32);
extern void HitRects_Register(void *);
extern void NameEntry_SetInputBlocked(O *, u32);
extern void NameEntry_RefreshActionAvailability(O *);
extern void NameEntry_SetInputFocus(O *, u32, u32);
extern void HitRects_Unregister(void *);
extern E *NameEntry_PollChildDestruction(E *);
extern void UiObj_HideTree(O *);
extern void NameEntry_PollPendingWindow(O *);
extern void NameEntry_ProcessInput(O *);
extern void NameEntry_DispatchInputCommand(O *, u32);
extern s32 NameEntry_NavigateInputFocus(O *, u32, u32, u32, u32);
extern void UiObj_Destroy(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern void Text_SelectFontPaletteTwoAndClearWindowOverride(void);
extern void Text_SelectFontPaletteZeroAndClearWindowOverride(void);
extern s32 Stub_ReturnZero(O *, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 NameEntry_HandleWindowMessage(O *o, u32 *m)
{
    s32 i;
    void *z;
    void *r4;
    u32 r4u;
    switch (m[0]) {
    case 1:
        gNameEntryWindow = o;
        o->f85 = m[1];
        z = i = 0;
        goto c1;
    b1:
        o->arr[i] = z;
        i++;
    c1:
        if (i < 7) goto b1;
        o->f1f8 = 0;
        o->f1fc = 0;
        o->f84 = 0;
        o->f86 = 0;
        o->f87 = 0;
        o->f88 = 5;
        o->f8c = 0;
        o->f90 = 5;
        o->f200 = ResourceLoad_Start(gNameEntryResourceLoadDescriptors, 8, o);
        Text_SelectFontPaletteOneWithWindowOverride();
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        break;
    case 7:
        UiObj_ShowTree();
        break;
    case 3:
        o->f84 = 1;
        r4 = ResourceLoad_GetFilePayloadByKey(o->f200, gNameEntryResourceLookupName);
        HitRects_Init(o->f98);
        o->arr[0] = NameEntry_CreateLayout0Window(o->f85, r4);
        o->arr[1] = NameEntry_CreateModeTextWindow(o->f85, r4);
        o->arr[2] = NameEntry_CreateKeyboardWindow(o->f85, o->f86, o->f87, -1, -1, r4, o);
        o->arr[3] = NameEntry_CreateLayout10Window(o->f85, r4);
        o->arr[4] = NameEntry_CreateLayoutSelectorWindow(o->f85, o->f86, -1, r4, o);
        o->arr[5] = NameEntry_CreateActionWindow(o->f85, o->f87, -1, r4, o);
        o->arr[6] = NameEntry_CreateTextSlotsWindow(o->f85, r4, o);
        if (o != 0) o->f78_7 = 0;
        Sound_PlayMenuEffect(12);
        break;
    case 8:
        if (o->b0 == 0 && o->f84 == 1) {
            s32 all = 1;
            i = 0;
            goto c2;
        b2:
            {
                E *e = o->arr[i];
                s32 v = e != 0 ? e->b0 : 1;
                if (v == 0) all = 0;
            }
            i++;
        c2:
            if (i < 7) goto b2;
            o->b0 = all;
            if (o->b0 == 0) break;
            HitRects_Register(o->f98);
            NameEntry_SetInputBlocked(o, 0);
            NameEntry_RefreshActionAvailability(o);
            NameEntry_SetInputFocus(o, 0, 0);
            o->f84 = 2;
        }
        if (o->b1 != 0) {
            HitRects_Unregister(o->f98);
            i = 0;
            goto c3;
        b3:
            {
                E *e = o->arr[i];
                if (e != 0 && e->b2 == 0 && e->b3 == 0) {
                    e->b0 = 0;
                    e->b1 = 1;
                    e->b2 = 1;
                }
            }
            i++;
        c3:
            if (i < 7) goto b3;
            o->b1 = 0;
            o->f1fc = 1;
        } else if (o->f1fc != 0) {
            i = 0;
            goto c4;
        b4:
            {
                E *p = NameEntry_PollChildDestruction(o->arr[i]);
                o->arr[i] = p;
                if (p != 0) return 0;
            }
            i++;
        c4:
            if (i < 7) goto b4;
            o->f1fc = 0;
            UiObj_HideTree(o);
        } else {
            NameEntry_PollPendingWindow(o);
        }
        break;
    case 12:
        if (o->b0 != 0) NameEntry_ProcessInput(o);
        break;
    case 16:
        o->f8a = m[1];
        break;
    case 17:
        o->f8a = 1;
        break;
    case 18:
        NameEntry_DispatchInputCommand(o, m[1]);
        break;
    case 19:
        o->f90 = 5;
        break;
    case 20: {
        u32 a = (u8)(u16)m[1];
        u32 b = (u8)(u16)((s32)m[1] >> 16);
        switch (a) {
        case 0:
            switch (b) {
            case 0: r4u = 1; break;
            case 1: r4u = 3; break;
            case 2:
            case 3: r4u = 2; break;
            }
            break;
        case 1:
            switch (b) {
            case 0: r4u = 3; break;
            case 1: r4u = (o->f90 == 2) ? 2 : 0; break;
            }
            break;
        case 2:
            switch (b) {
            case 0: r4u = 1; break;
            case 1: r4u = 3; break;
            case 2:
            case 3: r4u = 0; break;
            }
            break;
        case 3:
            switch (b) {
            case 0: r4u = (o->f90 == 2) ? 2 : 0; break;
            case 1: r4u = 1; break;
            }
            break;
        }
        return NameEntry_NavigateInputFocus(o, r4u, a, b, m[2]);
    }
    case 4:
        if (o != 0) o->f78_7 = 1;
        break;
    case 6:
        o->b3 = 1;
        z = i = 0;
        goto c5;
    b5:
        if (o->arr[i] != 0) {
            UiObj_Destroy(o->arr[i]);
            o->arr[i] = z;
        }
        i++;
    c5:
        if (i < 7) goto b5;
        if (o->f200 != 0) {
            ResourceLoad_RequestDestroy(o->f200);
            o->f200 = 0;
        }
        if (o->b4 != 0) {
            UiObj_Destroy(o);
            o->b4 = 0;
        }
        break;
    case 2:
        if (o->f85 == 0) Text_SelectFontPaletteTwoAndClearWindowOverride();
        else Text_SelectFontPaletteZeroAndClearWindowOverride();
        gNameEntryWindow = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
#pragma opt_strength_reduction reset
