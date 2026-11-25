#include "types.h"

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x78 - 0x1a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 pad8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

typedef struct { u32 a, b, c; } V3;
extern const V3 gUiObjectDestroyMessageTemplate;
extern void UiObj_CallHandler(O *o, void *v);
extern void UiObj_ReleaseTreeRecords(O *o);
extern void UiObj_SetVisible(O *o, s32 v);

void UiObj_Destroy(O *o)
{
    V3 v;

    if (o == 0) {
        return;
    }
    v = gUiObjectDestroyMessageTemplate;
    UiObj_CallHandler(o, &v);
    if (o->b0 == 0) {
        UiObj_ReleaseTreeRecords(o);
        return;
    }
    UiObj_SetVisible(o, 0);
    o->b6 = 1;
}
