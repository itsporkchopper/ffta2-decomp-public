#include "types.h"

typedef struct { u8 categoryId; u8 p[15]; } E;

typedef struct {
    u8 pad0[0x85];
    u8 pendingAction;
    u8 pad1[0x376 - 0x86];
    u16 categoryIndex;
    E categories[1];
} O;

typedef struct { u8 action; u8 pad; u16 categoryId; u16 itemId; } R;

extern u16 ItemSelect_GetSelectedItem(void *p);

s32 ItemSelect_ConsumeResult(O *selector, R *result)
{
    u8 action = selector->pendingAction;
    if (action == 0) return 0;
    switch (action) { case 0: return 0; default: break; }
    if (result != 0) {
        result->action = action;
        result->categoryId = selector->categories[selector->categoryIndex].categoryId;
        result->itemId = ItemSelect_GetSelectedItem(*(void **)((u8 *)selector + 0x3fc));
    }
    selector->pendingAction = 0;
    return 1;
}
