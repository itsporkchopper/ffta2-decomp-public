#include "types.h"

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;

extern u32 Obj_ShowMessageWindowAndWaitOpen(T *t, u32 a, u32 b);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void Obj_CloseAndDestroy(T *t, u32 *h, u32 f);

void Obj_ShowMessageAndWaitForAcknowledge(T *t, u32 a, u32 b)
{
    u32 h;
    u8 b1;
    u8 b0;
    u32 r8;
    h = Obj_ShowMessageWindowAndWaitOpen(t, a, b);
    for (;;) {
        r8 = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&b1, &b0) != 0) r8 = 1;
        }
        if ((r8 & 3) != 0) break;
        t->f0c(1);
    }
    Obj_CloseAndDestroy(t, &h, 0);
}
