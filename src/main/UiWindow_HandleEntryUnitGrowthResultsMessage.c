#include "types.h"
#pragma opt_propagation off
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 rest : 30; } Fu;
typedef struct { s32 b0 : 1; s32 rest : 31; } Fs;
typedef struct { u16 h0; u16 h2; u8 b4; u8 b5; u8 pad[2]; Fs f8; u32 fc; } D;
typedef struct { s32 type; D *p; u32 id; } M;
typedef struct O {
    u8 pad[0x7c];
    u8 b7c;
    u8 pad7d[3];
    u16 h80;
    u16 h82;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 b87;
    u16 h88;
    u16 h8a;
    Fu f8c;
    struct O *f90;
    struct O *f94[6];
    u32 fac;
    u32 fb0;
} O;
typedef struct { u8 a; u8 b; u32 c; } S;
extern u32 MenuWidget_GetSavedEntryResultCode(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 ResourceLoad_Start(void *s, u32 n, void *o);
extern void UiObj_SetRect(void *o, s32 a, s32 b, u32 c, u32 d);
extern void UiObj_ShowTree(void *o);
extern void *ResourceLoad_GetSoundPlayerByKey(u32 a, u32 b);
extern void SndPlayer_Start(void *a, u32 b);
extern O *UiWindow_CreateEntryResultsLayoutChild(u32 a);
extern void UiWindow_CreateEntryUnitGrowthResults(O *o);
extern void MenuWidget_ClearEntryUnitAssignmentsThunk(u32 a);
extern O *UiObj_DestroyIfClosed(O *o);
extern void UiObj_HideTree(void *o);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void SndPlayer_FadeVolume(void *a, u32 b, u32 c);
extern u32 UiObj_RefreshPrimaryImageListPolygonIds(O *o);
extern void UiObj_RefreshImageListPolygonIds(O *o, u32 a);
extern void ResourceLoad_RequestDestroy(u32 a);
extern s32 Stub_ReturnZero(void *o, s32 a);
s32 UiWindow_HandleEntryUnitGrowthResultsMessage(O *o, M *m)
{
    S s[2];
    u8 pr[2];
    D *d;
    s32 a, b;
    O *q;
    u32 v, k, w, h;
    u8 n;
    s32 i;
    switch (m->type) {
    case 1:
        d = m->p;
        *(u32 *)&o->f8c = 0;
        o->h80 = d->h0;
        o->h82 = d->h2;
        v = d->b4;
        if (v == 0) v = MenuWidget_GetSavedEntryResultCode(o->h80);
        o->b84 = v;
        o->b85 = d->b5;
        o->f8c.b0 = d->f8.b0;
        o->fac = d->fc;
        o->h8a = 0;
        o->h88 = 0x38;
        o->f90 = 0;
        MI_CpuFill8(o->f94, 0, 0x18);
        o->b7c = 1;
        n = 0;
        switch (o->b84) {
        case 2:
        case 3:
            v = 0x2f;
            break;
        default:
            v = 0x24;
            break;
        }
        o->b87 = v;
        w = ((volatile O *)o)->b87;
        s[0].a = 8;
        s[0].b = 0xff;
        s[0].c = w;
        h = o->h82;
        n++;
        if (h != 0) {
            s[1].a = 0xd;
            s[1].b = 0xff;
            s[1].c = h;
            n++;
        }
        o->fb0 = ResourceLoad_Start(s, n, o);
        break;
    case 7:
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    case 3:
        SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(o->fb0, o->b87), 0);
        o->f90 = UiWindow_CreateEntryResultsLayoutChild(o->fac);
        UiWindow_CreateEntryUnitGrowthResults(o);
        o->b7c = 3;
        break;
    case 5:
        if (((s32)(*(u32 *)&o->f8c << 31) >> 31) != 0) MenuWidget_ClearEntryUnitAssignmentsThunk(o->h80);
        o->b7c = 4;
        break;
    case 8:
        if (o->h8a < 0x96) o->h8a++;
        if (((s32)(*(u32 *)&o->f8c << 30) >> 31) == 0) break;
        if (o->h88 != 0) o->h88--;
        o->f90 = UiObj_DestroyIfClosed(o->f90);
        if (o->f90 != 0) break;
        a = 0;
        goto c1;
    b1:
        o->f94[a] = UiObj_DestroyIfClosed(o->f94[a]);
        if (o->f94[a] != 0) goto d1;
        a++;
    c1:
        if (a < o->b86) goto b1;
    d1:
        if (o->h88 == 0 && a == o->b86) {
            *(u32 *)&o->f8c &= ~2;
            UiObj_HideTree(o);
        }
        break;
    case 12:
        if (o->b7c != 4) break;
        if (o->h88 != 0) {
            o->h88--;
            break;
        }
        b = Pad_GetPressed();
        a = Touch_GetFlags();
        if (Touch_GetPos(&pr[1], &pr[0]) != 0) {
            if (a & 2) b = 3;
        }
        if ((b & 3) == 0) break;
        a = 0;
        goto c2;
    b2:
        if (o->f94[a] != 0) k = o->f94[a]->b7c == 4;
        else k = 1;
        if (k == 0) goto d2;
        a++;
    c2:
        b = ((volatile O *)o)->b86;
        if (a < b) goto b2;
    d2:
        if (a < b) break;
        i = 0;
        n = 5;
        goto c3;
    b3:
        q = o->f94[i];
        if (q != 0) {
            q->b7c = n;
            UiObj_HideTree(q);
        }
        i++;
    c3:
        if (i < o->b86) goto b3;
        q = o->f90;
        if (q != 0) {
            q->b7c = 5;
            UiObj_HideTree(q);
        }
        *(u32 *)&o->f8c |= 2;
        SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(o->fb0, o->b87), 0x1e, 0);
        o->h88 = 0x1e;
        o->b7c = 5;
        break;
    case 10:
        a = 0;
        if (o->f90 != 0) a = UiObj_RefreshPrimaryImageListPolygonIds(o->f90);
        b = 0;
        goto c4;
    b4:
        if (o->f94[b] != 0) UiObj_RefreshImageListPolygonIds(o->f94[b], a);
        b++;
    c4:
        if (b < o->b86) goto b4;
        break;
    case 6:
        o->b7c = 6;
        break;
    case 2:
        if (o->fb0 != 0) {
            ResourceLoad_RequestDestroy(o->fb0);
            o->fb0 = 0;
        }
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
