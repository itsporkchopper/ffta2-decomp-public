#include "types.h"
typedef struct { s32 b0 : 1; s32 b1 : 1; } Fl;
typedef struct {
    u8 pad0[0x84];
    u16 h84;
    u8 pad86[10];
    u8 b90;
    u8 b91;
    u8 b92;
    u8 b93;
    u16 h94;
    u16 h96;
    u16 h98;
    u16 h9a;
    Fl f9c;
    u8 pada0[0x80];
    u32 f120;
    u32 f124;
} O;
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void *ResourceLoad_GetSoundPlayerByKey(u32 a, u32 b);
extern void SndPlayer_FadeVolume(void *a, u32 b, u32 c);
s32 UiWindow_PollSegmentedTextAdvance(O *o)
{
    u8 pr[2];
    u32 r5, r6;
    if (o->h94 < 0xffff) o->h94++;
    if (o->h96 != 0 && o->h94 >= o->h96) return 1;
    if (o->f9c.b1 != 0) return 0;
    if (o->h9a == 0) return 0;
    if (o->h98 != 0 && o->h94 < o->h98) return 0;
    r6 = Pad_GetPressed();
    r5 = Touch_GetFlags();
    if (Touch_GetPos(&pr[1], &pr[0]) != 0) {
        if (r5 & 2) r6 = o->h9a;
    }
    if ((r6 & o->h9a) == 0) return 0;
    if (o->b91 < o->b90 - 1) return 1;
    if (o->f9c.b0 == 0) return 1;
    if (o->h94 >= 0xf0) return 1;
    SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(o->f124, 0x2e), 0x1e, 0);
    o->h96 = 0x22;
    o->h94 = 0;
    *(u32 *)&o->f9c |= 2;
    return 0;
}
