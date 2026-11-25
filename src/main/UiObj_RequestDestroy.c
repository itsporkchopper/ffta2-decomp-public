#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    Slot slots[2];
    s32 f58;
    s32 f5c;
    s16 f60;
    u8 f62;
    u8 f63;
    u32 f64;
    s16 f68;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct { u32 a, b, c; } V3;

extern const V3 gUiObjectRequestDestroyMessageTemplate;
extern void UiObj_CallHandler(O *o, V3 *v);
extern void UiObj_Destroy(O *o);
extern void UiObj_HideTree(O *o);

void UiObj_RequestDestroy(O *o)
{
    V3 v;

    if (o == 0) {
        return;
    }
    o->b5 = 1;
    if (o->b0 == 0 || o->b2 == 0) {
        v = gUiObjectRequestDestroyMessageTemplate;
        UiObj_CallHandler(o, &v);
        UiObj_Destroy(o);
        return;
    }
    UiObj_HideTree(o);
}
