#include "types.h"

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } CB;

extern void ItemSelect_RequestCloseTree(void *window);
extern u32 ItemSelect_IsClosed(void *window);
extern void ItemSelect_DestroyWindow(void *window);

u32 Shop_CloseItemSelector(CB *yieldTask, void *itemSelector)
{
    if (itemSelector == 0) {
        return 0;
    }
    ItemSelect_RequestCloseTree(itemSelector);
    goto c;
b:
    yieldTask->cb(1);
c:
    if (ItemSelect_IsClosed(itemSelector) == 0) goto b;
    ItemSelect_DestroyWindow(itemSelector);
    return 0;
}
