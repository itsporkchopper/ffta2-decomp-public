#include "types.h"

typedef struct M { s32 id; s32 a; s32 b; } M;
typedef struct S16 { u16 x[8]; } S16;
typedef struct Rc { s32 l, t, r, b; } Rc;
typedef struct Q { u8 pad[4]; s16 h4; s16 h6; u16 h8; u16 ha; } Q;

typedef struct O {
    u8 pad[0x1c];
    s16 h1c;
    s16 h1e;
    u16 h20;
    u16 h22;
    u8 sub[0x54];
    u32 f78;
    s32 f7c;
    s32 f80;
    u8 f84;
    u8 f85;
    u8 pad86[2];
    struct O *f88;
    s32 f8c;
    u8 f90[1];
} O;

extern s32 gUiWindows[];
extern const char gUiWindowUnitSummaryLoadDescriptors[];
extern const char gUiWindowUnitSummaryLayoutKeyStorage[];
extern const S16 gUiWindowUnitSummaryTransitionPreset;

extern s32 ResourceLoad_Start(const char *a, s32 b, void *c);
extern s32 ResourceLoad_GetFilePayloadByKey(s32 a, const char *b);
extern Q *UiElements_BuildFromLayout(void *a, s32 b, s32 c, void *d);
extern u8 *UiElement_FindById(void *p, s32 n);
extern void UiList_SetItemDrawCallback(void *a, void *b);
extern void UiWindow_DrawUnitSummaryRow(void);
extern void UiWindow_UpdateUnitSummary(O *o);
extern void UiObj_SetRect(O *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ConfigureTransitions(O *o, void *p);
extern void UiObj_ShowTree(O *o);
extern void UiTextPanel_SetGroupOffset(s32 a, s32 b, s32 c);
extern void UiTextPanel_Show(s32 a, s32 b, s32 c, s32 d);
extern void Sound_PlayMenuEffect(s32 n);
extern void HitRects_Init(void *p);
extern void HitRects_Add(void *p, void *r, s32 n);
extern void HitRects_Register(void *p);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(void *p, s32 a, s32 b, s32 c);
extern s32 UiTextPanel_GetTouchStateById(s32 n);
extern void UiObj_RequestDestroy(O *o);
extern void UiElements_ClearTextUploadMarks(void *p);
extern void UiWindow_RefreshUnitSummaryImageAttributes(O *o);
extern void HitRects_Unregister(void *p);
extern void UiTextPanel_HideGroup(s32 n);
extern void ResourceLoad_RequestDestroy(s32 h);
extern s32 Stub_ReturnZero(O *o, s32 n);

s32 UiWindow_HandleUnitSummaryMessage(O *self, M *m)
{
    S16 buf;
    Rc r;
    u8 pr[2];
    Q *q;
    s32 h;
    u32 k, t;
    u8 old;

    switch (m->id) {
    case 1:
        gUiWindows[2] = (s32)self;
        self->f7c = m->a;
        self->f80 = m->b;
        self->f84 = 1;
        self->f85 = 0;
        self->f8c = ResourceLoad_Start(gUiWindowUnitSummaryLoadDescriptors, 5, self);
        break;
    case 7:
        h = ResourceLoad_GetFilePayloadByKey(self->f8c, gUiWindowUnitSummaryLayoutKeyStorage);
        if (self == 0) q = 0;
        else q = UiElements_BuildFromLayout((u8 *)self + 0x24, h, 0xa, self);
        self->f88 = *(O **)(UiElement_FindById((u8 *)self + 0x24, 0x16) + 0x14);
        UiList_SetItemDrawCallback(self->f88, UiWindow_DrawUnitSummaryRow);
        UiWindow_UpdateUnitSummary(self);
        UiObj_SetRect(self, q->h4, q->h6, q->h8, q->ha);
        buf = gUiWindowUnitSummaryTransitionPreset;
        UiObj_ConfigureTransitions(self, &buf);
        UiObj_ShowTree(self);
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0);
        UiTextPanel_Show(0, 3, 0x23de, 0);
        break;
    case 3:
        Sound_PlayMenuEffect(0x16);
        self->f84 = 3;
        break;
    case 5:
        r.l = self->h1c;
        r.t = self->h1e;
        r.r = r.l + self->h20;
        r.b = r.t + self->h22;
        HitRects_Init(self->f90);
        HitRects_Add(self->f90, &r, 1);
        HitRects_Register(self->f90);
        self->f84 = 4;
        break;
    case 12:
        if (self->f84 != 4) break;
        old = self->f85;
        k = Pad_GetPressed();
        t = Touch_GetFlags();
        if (t != 0) {
            if (Touch_GetPos(&pr[1], &pr[0]) != 0) {
                if (t & 4) {
                    if (HitRects_FindAt(self->f90, pr[1], pr[0], 1) >= 0) k = 0x10;
                } else if (t & 2) {
                    if (UiTextPanel_GetTouchStateById(3) == 3) k = 2;
                }
            }
        }
        if (k & 2) {
            UiObj_RequestDestroy(self);
        } else if (k & 0x20) {
            if (self->f85 == 0) self->f85 = 3;
            else self->f85--;
        } else if (k & 0x10) {
            if (self->f85 == 3) self->f85 = 0;
            else self->f85++;
        }
        if (self->f85 != old) {
            s32 w;
            if (self->f88 != 0 && (w = self->f88->f7c) != 0) UiElements_ClearTextUploadMarks((u8 *)w + 0x24);
            Sound_PlayMenuEffect(8);
        }
        break;
    case 10:
        UiWindow_RefreshUnitSummaryImageAttributes(self);
        break;
    case 4:
        HitRects_Unregister(self->f90);
        UiTextPanel_HideGroup(0);
        Sound_PlayMenuEffect(3);
        self->f84 = 5;
        if (self != 0) self->f78 |= 0x80;
        break;
    case 2:
        if (self->f8c != 0) {
            ResourceLoad_RequestDestroy(self->f8c);
            self->f8c = 0;
        }
        gUiWindows[2] = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
