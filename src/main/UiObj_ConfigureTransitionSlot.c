#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 duration;
    s16 f4;
    s16 f6;
} UiTransitionSlotAccess;

typedef struct UiObjectTransitionAccess {
    u32 f0;
    struct UiObjectTransitionAccess *parent;
    struct UiObjectTransitionAccess *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    UiTransitionSlotAccess slots[2];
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

typedef struct {
    u16 duration;
    s16 b;
    s16 c;
    u8 f6;
} UiTransitionDescriptorAccess;

void UiObj_ConfigureTransitionSlot(UiObjectTransitionAccess *object, u32 i, UiTransitionDescriptorAccess *descriptor)
{
    UiTransitionSlotAccess *slot;

    if (object == 0) {
        return;
    }
    if (i >= 2) {
        return;
    }
    slot = &object->slots[i];
    if (descriptor == 0) {
        slot->on = 0;
        return;
    }
    if (descriptor->duration == 0) {
        slot->on = 0;
        return;
    }
    slot->on = 1;
    slot->flag = descriptor->f6;
    slot->duration = descriptor->duration;
    slot->f4 = descriptor->b;
    slot->f6 = descriptor->c;
}
