#include "types.h"
typedef struct { u8 pad[0x81]; u8 b81; } O;
extern void UiObj_HideTree(void);
void UiWindow_RequestItemRewardRowHide(O *o, u8 v)
{
    if (o == 0) return;
    if (v != 0) {
        o->b81 = v;
        return;
    }
    UiObj_HideTree();
}
