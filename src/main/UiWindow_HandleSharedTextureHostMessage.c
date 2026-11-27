#include "types.h"

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    s32 flag : 1;
    s32 rest : 31;
} E;

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    u32 f8;
} E2;

typedef struct {
    u8 pad[0x7c];
    E e[2];
} S;

typedef struct {
    u8 pad[0x7c];
    E2 e[2];
} S2;

typedef struct {
    u8 pad[0x24];
    S *f24;
} G;

typedef struct {
    u32 f0;
} Msg;

extern G gUiWindows;

extern void UiObj_SetRect(void *o, u16 a, u16 b, s32 c, u16 d);
extern void UiObj_ShowTree(void *o);
extern s32 UiTexture_IsLoadRequestInactive(u32 h);
extern void UiTexture_ReleaseIfPresent(u32 h);
extern void UiWindow_ReleaseUnusedFaceTexture(E *e);
extern u32 Stub_ReturnZero(void *o, s32 v);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
u32 UiWindow_HandleSharedTextureHostMessage(S2 *o, Msg *m)
{

    switch (m->f0) {
    case 1:
    {
        s32 i;
        u32 z;
        gUiWindows.f24 = (S *)o;
        z = i = 0;
        goto c1;
    b1:
        o->e[i].f0 = z;
        o->e[i].b4 = z;
        o->e[i].f8 = z;
        i++;
    c1:
        if (i < 2) goto b1;
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        break;
    }
    case 8:
    {
        s32 i;
        E *e;
        i = 0;
        goto c2;
    b2:
        e = &gUiWindows.f24->e[i];
        if (e->f0 != 0) {
            if (e->flag != 0) {
                if (UiTexture_IsLoadRequestInactive(e->f0) == 0) {
                    e->flag = 0;
                }
            }
            UiWindow_ReleaseUnusedFaceTexture(e);
        }
        i++;
    c2:
        if (i < 2) goto b2;
        break;
    }
    case 2:
    {
        s32 i;
        E *e;
        u32 z;
        i = z = 0;
        goto c3;
    b3:
        e = &gUiWindows.f24->e[i];
        if (e->f0 != 0) {
            UiTexture_ReleaseIfPresent(e->f0);
            e->f0 = z;
        }
        i++;
    c3:
        if (i < 2) goto b3;
        gUiWindows.f24 = 0;
        break;
    }
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
