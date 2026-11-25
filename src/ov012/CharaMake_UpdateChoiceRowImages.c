#include "types.h"

typedef struct { u8 pad[8]; u32 lo : 8; u32 mid : 14; u32 b : 1; } O;
typedef struct { u8 pad[0x28]; s8 f28; u8 pad2[7]; s32 f30; s32 f34; } D;

extern O *UiElement_FindById(u8 *, s32);
extern void UiImage_UpdatePolygonId(O *);
extern void UiImage_ClearPolygonId(O *);

s32 CharaMake_UpdateChoiceRowImages(u8 *self, u8 *obj, s32 unused, s32 val) {
    u8 *p = *(u8 **)(self + 0x7c);
    s32 flag = 0;
    s32 v;
    O *o;
    if (p == 0) {
        v = 0;
    } else {
        v = *(s16 *)(p + 0x9e) * (*(s16 *)(p + 0xa6) + *(s16 *)(p + 0xa4))
            + (*(s16 *)(p + 0xa8) + *(s16 *)(p + 0xa2));
    }
    if (val == v) flag = 1;
    o = UiElement_FindById(obj, 0);
    o->b = flag && ((D *)*(u8 **)(self + 0x80))->f30 != 0;
    o = UiElement_FindById(obj, 1);
    o->b = flag && ((D *)*(u8 **)(self + 0x80))->f34 != 0;
    if (flag && ((D *)*(u8 **)(self + 0x80))->f34 != 0) {
        o->lo = ((D *)*(u8 **)(self + 0x80))->f28 & 0x1f;
        UiImage_UpdatePolygonId(o);
    } else {
        UiImage_ClearPolygonId(o);
    }
    return 1;
}
