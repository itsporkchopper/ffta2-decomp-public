#include "types.h"

typedef struct {
    u8 p0[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 f78_r : 24;
    u8 p1[0x27];
    u8 fa3;
    s32 fa4;
    u32 fa8_0 : 4;
    s32 fa8_4 : 1;
    u32 fa8_5 : 1;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    u8 p2[0x48];
    s32 fh[1];
} O;

extern s32 Obj_GetStateById(s32 h);
extern void Obj_DestroyById(s32 *h);

void UiWindow_FinalizeChoiceRequest(O *o)
{
    if (o == 0) {
        return;
    }
    if (o != 0) {
        o->f78_7 = 1;
    }
    if (Obj_GetStateById(*(s32 *)((u8 *)o + 0x100)) != 6) {
        Obj_DestroyById((s32 *)((u8 *)o + 0x100));
    }
    *(s32 *)((u8 *)o + 0x100) = -1;
    o->fa8_6 = 1;
    o->fa3 = 0x80;
}
