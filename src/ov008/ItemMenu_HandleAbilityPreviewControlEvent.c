#include "types.h"

typedef struct {
    u32 f0;
    u16 f4;
    u16 pad;
    u32 f8;
} E;

typedef struct {
    u8 pad[0x80];
    u8 *f80;
    u8 pad2[0x1d8 - 0x84];
    u32 f1d8;
} O;

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
} M;

extern s32 HelpWindow_IsClosed();
extern u32 ItemMenu_UpdateAbilityPreviewHelp(O *o, u16 a, s32 b, s32 c);

u32 ItemMenu_HandleAbilityPreviewControlEvent(O *o, M *m)
{
    E *e = (E *)(o->f80 + 0x6a0) + (m->f8 + 1);
    s32 r = 1;
    if (m->f4 != 0x8003) r = 0;
    if (o->f1d8 != 0) {
        if (HelpWindow_IsClosed() != 0) r = 1;
    }
    return ItemMenu_UpdateAbilityPreviewHelp(o, e->f4, r, 0);
}
