#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 Pad_GetHeld(void);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetReleased(void);
s32 func_0203b968(S *s, u32 n)
{
    switch (n) {
    case 7: s->f208 = Pad_GetHeld(); return 2;
    case 8: s->f208 = Pad_GetPressed(); return 2;
    case 9: s->f208 = Pad_GetRepeat(); return 2;
    case 10: s->f208 = Pad_GetReleased(); return 2;
    default: return -1;
    }
}
