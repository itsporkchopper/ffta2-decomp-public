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
    s32 fa8_7 : 1;
    u32 fa8_r : 24;
    void *fac;
    u32 fb0;
    u16 fb4;
    u8 pb6[2];
    u8 fb8[0xc];
    u8 fc4[0x18];
    s32 fdc;
    void *fe0;
} O;

extern s32 Obj_GetStateById(s32 h);
extern void Obj_DestroyById(s32 *h);
extern void ResourceLoad_RequestDestroy(void *p);

void UiWindow_FinalizeLoadedMessageRequest(O *o)
{
    if (o == 0) {
        return;
    }
    if (o != 0) {
        o->f78_7 = 1;
    }
    if (Obj_GetStateById(o->fdc) != 6) {
        Obj_DestroyById(&o->fdc);
    }
    o->fdc = -1;
    o->fa8_6 = 1;
    if (o->fe0 != 0) {
        ResourceLoad_RequestDestroy(o->fe0);
        o->fe0 = 0;
    }
    o->fa3 = 0x80;
}
