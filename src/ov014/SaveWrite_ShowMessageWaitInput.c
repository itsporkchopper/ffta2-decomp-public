#include "types.h"

typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;

extern s32 SaveWrite_ShowMessageWindow(Self *self);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern void Obj_CloseAndDestroy(Self *self, s32 *h, s32 v);

void SaveWrite_ShowMessageWaitInput(Self *self)
{
    s32 h;
    u8 a;
    u8 b;
    u32 k;
    h = SaveWrite_ShowMessageWindow(self);
    for (;;) {
        k = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&a, &b) != 0) k = 1;
        }
        if (k & 3) break;
        self->cb(1);
    }
    Obj_CloseAndDestroy(self, &h, 0);
}
