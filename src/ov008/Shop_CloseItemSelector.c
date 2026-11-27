#include "types.h"

typedef struct { u32 a; u32 b; u32 c; void (*cb)(u32); } CB;

extern void ItemSelect_RequestCloseTree(void *p);
extern u32 ItemSelect_IsClosed(void *p);
extern void ItemSelect_DestroyWindow(void *p);

u32 Shop_CloseItemSelector(CB *p, void *h)
{
    if (h == 0) {
        return 0;
    }
    ItemSelect_RequestCloseTree(h);
    goto c;
b:
    p->cb(1);
c:
    if (ItemSelect_IsClosed(h) == 0) goto b;
    ItemSelect_DestroyWindow(h);
    return 0;
}
