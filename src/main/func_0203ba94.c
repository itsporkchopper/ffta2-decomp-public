#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211c014[];
extern void func_01ff9218(void *, const char *, ...);
extern s32 Pad_GetHeld(void);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetReleased(void);
s32 func_0203ba94(S *s)
{
    s32 a;
    func_01ff9218(s, data_0211c014, &a);
    switch (a) {
    case 0:
        s->f208 = (Pad_GetPressed() & 2) != 0;
        break;
    case 1:
        s->f208 = (Pad_GetHeld() & 2) != 0;
        break;
    case 2:
        s->f208 = (Pad_GetRepeat() & 2) != 0;
        break;
    default:
        s->f208 = (Pad_GetReleased() & 2) != 0;
        break;
    }
    return 2;
}
