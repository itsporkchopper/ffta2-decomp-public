#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct UiObjectTransitionAccess {
    u32 f0;
    struct UiObjectTransitionAccess *parent;
    struct UiObjectTransitionAccess *child[4];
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
} UiObjectTransitionAccess;

typedef struct { u32 a, b, c; } V3;

extern void UiObj_ConfigureTransitionSlot(UiObjectTransitionAccess *o, s32 i, void *s);

void UiObj_ConfigureTransitions(UiObjectTransitionAccess *object, u8 *descriptors)
{
    if (object == 0) {
        return;
    }
    if (descriptors != 0) {
        UiObj_ConfigureTransitionSlot(object, 0, descriptors);
        UiObj_ConfigureTransitionSlot(object, 1, descriptors + 8);
    } else {
        UiObj_ConfigureTransitionSlot(object, 0, 0);
        UiObj_ConfigureTransitionSlot(object, 1, 0);
    }
}
