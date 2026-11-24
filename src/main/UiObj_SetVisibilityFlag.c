#include "types.h"

typedef struct UiObjectVisibilityAccess {
    u32 f0;
    struct UiObjectVisibilityAccess *parent;
    struct UiObjectVisibilityAccess *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x78 - 0x1a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 visible : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 pad8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectVisibilityAccess;

void UiObj_SetVisibilityFlag(UiObjectVisibilityAccess *object, u8 visibilityValue)
{
    if (object == 0) {
        return;
    }
    object->visible = visibilityValue;
}
