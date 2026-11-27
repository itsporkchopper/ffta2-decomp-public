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
extern s32 UiWindow_FormatSegmentedTextPage(O *o);
extern void UiWindow_SetSegmentedTextVariant(u32 a, void *b, u32 c);
extern void *ResourceLoad_GetPayloadByIndex(u32 a, u32 b);
extern void SndPlayer_Start(void *a, u32 b);
extern void MenuWidget_ApplyEntryStateFourteenTransition(u32 a);
u32 UiWindow_AdvanceSegmentedTextPage(O *o)
{
    o->b91++;
    if (o->b91 >= o->b90) return 0;
    UiWindow_FormatSegmentedTextPage(o);
    UiWindow_SetSegmentedTextVariant(o->f120, (u8 *)o + 0xa0, o->b93);
    o->h94 = 0;
    o->h96 = 0;
    o->h98 = 0x14;
    o->h9a = 3;
    if (o->f9c.b0 != 0 && o->b91 == o->b90 - 1) {
        SndPlayer_Start(ResourceLoad_GetPayloadByIndex(o->f124, 0)
, 0);
        MenuWidget_ApplyEntryStateFourteenTransition(o->h84);
        o->h98 = 0x3c;
    }
    return 1;
}
