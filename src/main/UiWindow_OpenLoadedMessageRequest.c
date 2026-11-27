#include "types.h"

typedef struct {
    u8 p0[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 f78_r : 24;
    u8 p1[0x2c];
    u32 fa8;
    void *fac;
    u32 fb0;
    u16 fb4;
} O;

extern void UiWindow_StartLoadedMessageRequest(O *o);
extern s32 UiObj_ShowTree(void *o);

s32 UiWindow_OpenLoadedMessageRequest(O *o)
{
    u32 w;
    if (o->fac == 0 && o->fb4 == 0xffff) {
        return 0xffff;
    }
    if (((s32)(o->fa8 << 23) >> 31) == 0) {
        o->fa8 |= 0x80;
    } else {
        UiWindow_StartLoadedMessageRequest(o);
    }
    if (o != 0) {
        o->f78_7 = 0;
    }
    return UiObj_ShowTree(o);
}
