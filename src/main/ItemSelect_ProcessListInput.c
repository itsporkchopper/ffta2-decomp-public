#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 f80_0 : 1;
    u32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    u32 f80_4 : 1;
    s32 f80_5 : 1;
    u8 pad2[0x1e8 - 0x84];
    void *f1e8;
} O;

extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern void func_020b472c(void *p, s32 a, s32 b, s32 c, s32 d);

void ItemSelect_ProcessListInput(O *o)
{
    void *p;
    s32 a, b, c;

    if (o == 0 || (p = o->f1e8) == 0) return;
    if (o->f80_5) return;
    a = Pad_GetPressed();
    b = Pad_GetRepeat();
    c = Pad_GetHeld();
    func_020b472c(p, a, b, c, Touch_GetFlags());
}
