#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 f7c;
    u8 pad2[7];
    u8 f84;
    u8 pad3[3];
    u8 (*f88)[2];
    s32 f8c;
} O;

extern s32 UiWindow_GetRequestChoiceIndex(s32);

s32 MenuWidget_TryReadValueChoiceHostResult(O *o, u8 *out)
{
    if (o->f7c != 1) return 0;
    if (o->f84 != 0) {
        if (out != 0) {
            s32 r = UiWindow_GetRequestChoiceIndex(o->f8c);
            out[0] = o->f84;
            out[1] = o->f88[r][2];
        }
        return 1;
    }
    return 0;
}
