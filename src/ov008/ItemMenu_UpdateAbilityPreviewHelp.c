#include "types.h"

typedef struct {
    u16 id;
    u8 b2;
    s8 b3;
    u8 flag0 : 1;
    u8 b5;
} P;

typedef struct {
    u8 pad[0x1d4];
    u16 f1d4;
} O;

extern s32 HelpWindow_IsClosed();
extern s32 HelpWindow_IsReady();
extern void Sound_PlayMenuEffect();
extern void MI_CpuFill8();
extern void HelpWindow_SetMessageWindowFlagNine();
extern void HelpWindow_CreateFromRequest();
extern void HelpWindow_RequestClose();
extern void HelpWindow_UpdateFromRequest();

u32 ItemMenu_UpdateAbilityPreviewHelp(O *o, u32 m, s32 a, s32 b)
{
    u16 id;
    P p;
    if (HelpWindow_IsClosed() != 0) {
        if (a == 0 && b == 0) goto ret0;
        id = m + 0x7918;
        if (id == 0xffff) {
            Sound_PlayMenuEffect(10);
            goto ret0;
        }
        MI_CpuFill8(&p, 0, 6);
        p.b3 = -16;
        p.id = id;
        p.flag0 = 1;
        HelpWindow_SetMessageWindowFlagNine(1);
        HelpWindow_CreateFromRequest(&p);
        o->f1d4 = id;
        return 3;
    }
    if (HelpWindow_IsReady() == 0) goto ret0;
    if (a != 0 && b == 0) {
        HelpWindow_RequestClose();
        return 6;
    }
    id = m + 0x7918;
    if (o->f1d4 != id && id != 0xffff) {
        MI_CpuFill8(&p, 0, 6);
        p.b3 = -16;
        p.id = id;
        p.flag0 = 1;
        HelpWindow_UpdateFromRequest(&p);
        o->f1d4 = id;
    }
    return 3;
ret0:
    return 0;
}
