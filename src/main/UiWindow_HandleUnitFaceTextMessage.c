#include "types.h"

typedef struct Ent {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 h8[2];
    u16 hc;
    u8 pad0e[0x22];
    u16 h30;
} Ent;

typedef struct Rec {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
} Rec;

typedef struct Part {
    u8 pad0[8];
    u32 f8_0 : 27;
    u32 f8_27 : 1;
    u32 f8_28 : 2;
    u32 f8_30 : 1;
    u8 padc[4];
    u16 f10;
    u8 pad12[6];
    void *f18;
} Part;

typedef struct Part2 {
    u8 pad0[8];
    u32 f8;
    u8 padc[2];
    s16 fe;
    u8 pad10[2];
    u16 f12;
    void *f14;
    u8 pad18[2];
    u8 f1a;
} Part2;

typedef struct Part3 {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[0xb];
    u8 f27;
} Part3;

typedef struct Dim {
    u8 pad0[2];
    s16 f2;
    u8 pad4[2];
    u16 f6;
} Dim;

typedef struct Obj {
    u8 pad0[0x24];
    u8 f24[0x5c];
    s32 f80;
    u8 f84;
    u8 f85;
    u16 f86;
    u8 f88;
    u8 pad89[3];
    s32 f8c;
    s16 f90;
    u16 f92;
    s16 f94;
    u16 f96;
    s32 pad98 : 4;
    s32 f98_4 : 1;
    s32 f98_5 : 1;
    s32 f98_6 : 1;
    s32 f98_7 : 1;
    s32 pad98b : 24;
    s32 f9c;
    s32 fa0;
} Obj;

extern void *gUiWindowSharedStatusLayoutResource;
extern Ent gUiWindowUnitFaceTextVariantElementIds[];
extern const u8 gUiWindowUnitFaceTextVariantZeroTransitionPreset[];
extern const u8 gUiWindowUnitFaceTextPaletteCycle[];
extern s32 gUiWindowSharedTextChoiceAndSequenceStorage;

extern Rec *UiElements_BuildFromLayout(void *p, void *g, s32 n, Obj *o);
extern void *UiElement_FindById(void *p, s32 n);
extern void UiImage_SetRelativePolygonId(void *p, s32 v);
extern Dim *UiTexture_GetRect(void *a, s32 b);
extern void UiElement_SetDrawCallback(void *p, void *f, Obj *o, s32 c);
extern void UiElement_SetVisibleWithChildren(void *p, s32 v);
extern void UiText_Clear(void *p);
extern void UiObj_SetRect(Obj *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ConfigureTransitions(Obj *o, const void *t);
extern void UiWindow_UpdateUnitFaceTextStats(Obj *o);
extern void UiWindow_ClearFaceAndText(Obj *o);
extern void UiWindow_ReleaseUnitFaceTexture(s32 h);
extern s32 UiWindow_AcquireUnitFaceTexture(s32 a, s32 *out);
extern s32 UiWindow_IsUnitFaceTexturePending(s32 h);
extern void UiText_SetMessage(void *p, u32 a, s32 z);
extern s32 Msg_MeasureMaxLineWidth(s32 a, s32 b);
extern void UiText_SetAlignment(void *p, u8 f);
extern s32 Unit_PassesEquippedItemAbilityGroupAvailabilityGate(s32 h);
extern void UiImage_SetPaletteIndex(void *p, s32 v);
extern s32 Stub_ReturnZero(Obj *o, s32 a);
extern void UiWindow_DrawUnitFaceTexture();

s32 UiWindow_HandleUnitFaceTextMessage(Obj *o, s32 *msg)
{
    Ent *ent;
    Rec *rec;
    Part2 *p2;
    Dim *dm;
    Part *q;
    s32 i;
    s32 loc;
    s32 b;
    s32 b2;
    s32 BB;
    s32 rr;
    s32 fl;
    void *BBp;
    s16 k;
    s32 off;
    s32 h0;
    s32 t;
    void *g;

    switch (*msg) {
    case 1:
        o->f84 = 1;
        *(u32 *)((u8 *)o + 0x98) = 0;
        o->f98_7 = 1;
        t = msg[1];
        if (t >= 2) t = 0;
        o->f85 = t;
        o->f80 = 0;
        o->f9c = 0;
        o->fa0 = 0;
        g = gUiWindowSharedStatusLayoutResource;
        ent = &gUiWindowUnitFaceTextVariantElementIds[0];
        k = ((volatile Obj *)o)->f85;
        off = k * 0x32;
        h0 = *(u16 *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + off);
        ent = (Ent *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + off);
        rec = 0;
        if (o != 0) rec = UiElements_BuildFromLayout(o->f24, g, h0, o);
        i = 0;
        goto lc;
    lb:
        UiImage_SetRelativePolygonId(UiElement_FindById(o->f24, ent->h8[i]), 0);
        i++;
    lc:
        if (i < 2) goto lb;
        p2 = UiElement_FindById(o->f24, ent->hc);
        o->f90 = p2->fe;
        o->f92 = p2->f12;
        dm = UiTexture_GetRect(p2->f14, p2->f1a);
        o->f94 = dm->f2;
        o->f96 = dm->f6;
        p2 = UiElement_FindById(o->f24, ent->h2);
        UiElement_SetDrawCallback(p2, UiWindow_DrawUnitFaceTexture, o, (o->f85 == 0 ? 2 : 3) & 0xff);
        UiElement_SetVisibleWithChildren(UiElement_FindById(o->f24, ent->h4), 0);
        p2 = UiElement_FindById(o->f24, ent->h6);
        p2->f8 |= 0x40000000;
        UiText_Clear(UiElement_FindById(o->f24, ent->h30));
        UiObj_SetRect(o, rec->f4, rec->f6, rec->f8, rec->fa);
        UiObj_ConfigureTransitions(o, gUiWindowUnitFaceTextVariantZeroTransitionPreset + o->f85 * 16);
        o->f84 = 2;
        break;
    case 3:
        UiWindow_UpdateUnitFaceTextStats(o);
        o->f8c = 0;
        o->f84 = 3;
        break;
    case 5:
        o->f84 = 4;
        break;
    case 8:
        ent = (Ent *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + o->f85 * 0x32);
        if (o->f9c != 0) {
            if (o->fa0 != 0) {
                UiWindow_ReleaseUnitFaceTexture(o->fa0);
                o->fa0 = 0;
            }
            o->fa0 = UiWindow_AcquireUnitFaceTexture(o->f9c, &loc);
            if (o->fa0 != 0 || loc == 0) o->f9c = 0;
        } else {
            if (o->f98_6 != 0) {
                if (o->fa0 != 0) {
                    o->f98_6 = UiWindow_IsUnitFaceTexturePending(o->fa0);
                    if (o->f98_6 == 0) {
                        b = 0;
                        q = UiElement_FindById(o->f24, ent->h30);
                        if (gUiWindowSharedTextChoiceAndSequenceStorage != -1) {
                            ((Part3 *)q)->f27 = 1;
                            ((Part3 *)q)->f18 = gUiWindowSharedTextChoiceAndSequenceStorage;
                            UiText_SetMessage(q, o->f86, 0);
                        } else {
                            ((Part3 *)q)->f27 = 0;
                            UiText_SetMessage(q, o->f86, 0);
                        }
                        q->f8_27 = (o->f98_4 != 0);
                        switch (o->f88) {
                        case 0:
                            break;
                        case 1:
                            b = 1;
                            break;
                        case 2:
                            if (Msg_MeasureMaxLineWidth(o->f86, 0) > q->f10) b = 1;
                            break;
                        }
                        UiText_SetAlignment(q, b != 0);
                    }
                } else {
                    o->f98_6 = 0;
                }
            }
            if (o->f80 != 0) {
                BB = 0;
                if (o->f98_5 == 0) {
                    rr = Unit_PassesEquippedItemAbilityGroupAvailabilityGate(o->f80);
                    if (rr != 0) BB = 1;
                }
                if (BB != 0) {
                    o->f8c = o->f8c + 1;
                    if (o->f8c == 0x40) o->f8c = 0;
                }
            }
        }
        break;
    case 10:
        if (o->f80 != 0) {
            p2 = (Part2 *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + o->f85 * 0x32);
            p2 = UiElement_FindById(o->f24, ((Ent *)p2)->hc);
            UiTexture_GetRect(p2->f14, p2->f1a);
            BB = 0;
            if (o->f98_5 == 0) {
                rr = Unit_PassesEquippedItemAbilityGroupAvailabilityGate(o->f80);
                if (rr != 0) BB = 1;
            }
            if (BB != 0) {
                UiImage_SetPaletteIndex(p2, gUiWindowUnitFaceTextPaletteCycle[(u32)o->f8c >> 3]);
            } else {
                UiImage_SetPaletteIndex(p2, 1);
            }
        }
        break;
    case 4:
        o->f84 = 5;
        break;
    case 6:
        UiWindow_ClearFaceAndText(o);
        o->f98_7 = 1;
        o->f84 = 6;
        break;
    case 2:
        o->f98_6 = 0;
        UiWindow_ClearFaceAndText(o);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
