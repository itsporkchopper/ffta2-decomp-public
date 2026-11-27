#include "types.h"
extern void UiWindow_RegisterNumericWindow(s32, void *);
extern void MI_CpuCopy8(void *, void *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void *ResourceLoad_Start(void *, s32, void *);
extern void *ResourceLoad_GetFilePayloadByKey(void *, void *);
extern void *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void *UiElement_FindById(void *, u32);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiWindow_RefreshDisplayedNumericValue(void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern void LineStepper_StepYMajor(void *);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void SaveData_AdjustBoundedIntCounter(s32);
extern void SaveData_AdjustChargeAmountClamped(s32);
extern void UiWindow_PlayNumericAdjustmentSound(void *);
extern void UiObj_RequestDestroy(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern s32 Stub_ReturnZero(void *, s32);
extern u32 gUiWindowNumericLayoutLoadDescriptor[2];
extern u8 gUiWindowNumericLayoutKeyStorage[];
extern u32 gUiWindowNumericVariantElementIds[];
extern u16 gUiWindowNumericTransitionPreset[8];

typedef struct { s32 f0 : 1; u32 r : 31; } C4;
typedef struct { u32 w[2]; } W2;
typedef struct { u16 h[8]; } B;

typedef struct {
    u8 pad0[0x78]; u32 f78; u32 f7c; s32 f80; s32 f84; u32 f88; s32 f8c; s16 h90; s16 h92;
    u32 f94; u8 pad1[0x24]; s32 fbc; u32 fc0; C4 fc4; void *fc8;
} O;

s32 UiWindow_HandleNumericWindowMessage(O *o, u32 *m) {
    switch (m[0]) {
    case 1: {
        W2 loc = *(W2 *)gUiWindowNumericLayoutLoadDescriptor;
        *(u32 *)&o->fc4 = 0;
        {
            u32 t = m[1];
            o->f7c = t;
            UiWindow_RegisterNumericWindow(t, o);
        }
        if (m[2] != 0) MI_CpuCopy8((void *)m[2], (u8 *)o + 0x84, 0x10);
        else MI_CpuFill8((u8 *)o + 0x84, 0, 0x10);
        if (o->f7c == 4 && o->f84 == 0) o->f84 = 2;
        o->f80 = 1;
        MI_CpuFill8((u8 *)o + 0x94, 0, 0x2c);
        o->fc8 = ResourceLoad_Start(&loc, 1, o);
        break;
    }
    case 7: {
        void *r;
        u8 *p;
        s32 k, i;
        s16 a, b, c, d;
        B bb;
        r = ResourceLoad_GetFilePayloadByKey(o->fc8, gUiWindowNumericLayoutKeyStorage);
        if (o == 0) p = 0;
        else p = UiElements_BuildFromLayout((u8 *)o + 0x24, r, 6, o);
        switch (o->f7c) {
        case 1: k = 0; break;
        case 0: case 2: k = 1; break;
        case 3: k = 2; break;
        case 4: k = 3; break;
        default: break;
        }
        i = 0;
        goto c7;
    b7:
        {
            void *q = UiElement_FindById((u8 *)o + 0x24, gUiWindowNumericVariantElementIds[i]);
            UiElement_SetVisibleWithChildren(q, (u8)(i == k ? 1 : 0));
        }
        i++;
    c7:
        if ((u32)i < 4) goto b7;
        UiWindow_RefreshDisplayedNumericValue(o);
        {
            s32 mode = o->f8c;
            a = *(s16 *)(p + 4);
            b = *(s16 *)(p + 6);
            c = *(s16 *)(p + 8);
            d = *(s16 *)(p + 10);
            switch (mode) {
            case 1: case 2:
                if (o->h90 > 0x800) o->h90 = a + (o->h90 - 0xfff);
                if (o->h92 > 0x800) o->h92 = b + (o->h92 - 0xfff);
                a = o->h90;
                b = o->h92;
                if (o->f8c == 2) b = b - d;
                break;
            case 3:
                if (o->h90 > 0x800) o->h90 = o->h90 - 0xfff;
                if (o->h92 > 0x800) o->h92 = o->h92 - 0xfff;
                a = a + o->h90;
                b = b + o->h92;
                break;
            case 0:
            default:
                break;
            }
        }
        UiObj_SetRect(o, a, b, (u16)c, (u16)d);
        bb = *(B *)gUiWindowNumericTransitionPreset;
        if (o->f7c == 4) {
            bb.h[1] = 0x40;
            bb.h[5] = 0x40;
        }
        UiObj_ConfigureTransitions(o, &bb);
        o->f80 = 3;
        UiObj_ShowTree(o);
        break;
    }
    case 5:
        o->f80 = 4;
        break;
    case 8:
        if (o->f80 == 4) {
            u32 cur;
            if (o->fbc > 0) {
                LineStepper_StepYMajor((u8 *)o + 0x94);
                switch (o->f84) {
                case 0:
                    {
                        u32 v = *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc);
                        SaveData_AdjustBoundedIntCounter(o->f94 - v);
                    }
                    break;
                case 2:
                    {
                        u32 v = *(u16 *)(SaveData_GetUnitRosterBase() + 0x25e0);
                        SaveData_AdjustChargeAmountClamped(o->f94 - v);
                    }
                    break;
                default:
                    o->f88 = o->f94;
                    break;
                }
                UiWindow_RefreshDisplayedNumericValue(o);
                if (o->fbc <= 0) UiWindow_PlayNumericAdjustmentSound(o);
            } else {
                switch (o->f84) {
                case 0: cur = *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc); break;
                case 2: cur = *(u16 *)(SaveData_GetUnitRosterBase() + 0x25e0); break;
                default: cur = o->f88; break;
                }
                if (o->fc0 != cur) UiWindow_RefreshDisplayedNumericValue(o);
                if (o->fc4.f0) {
                    UiObj_RequestDestroy(o);
                    o->f80 = 5;
                    if (o != 0) o->f78 |= 0x80;
                    o->fc4.f0 = 0;
                }
            }
        }
        break;
    case 2:
        if (o->fc8) {
            ResourceLoad_RequestDestroy(o->fc8);
            o->fc8 = 0;
        }
        UiWindow_RegisterNumericWindow(o->f7c, 0);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
