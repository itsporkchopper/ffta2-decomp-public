#include "types.h"

typedef struct O { u8 pad0[0x300]; s16 pad300[0x54 / 2]; s16 ids[3]; } O;
extern s32 TextObject_IsGlyphRevealCompleteById(s32 id, s32 v);

s32 Obj_IsMessageWindowGlyphRevealComplete(O *o, s32 a, s32 b)
{
    if (TextObject_IsGlyphRevealCompleteById(o->ids[a], b) != 0 || (a == 0 && b == 0)) {
        return 1;
    } else {
        return 0;
    }
}
