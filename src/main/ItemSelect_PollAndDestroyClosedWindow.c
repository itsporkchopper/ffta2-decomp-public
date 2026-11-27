#include "types.h"

extern s32 ItemSelect_IsClosed(void *p);
extern void ItemSelect_DestroyWindow(void *p);

s32 ItemSelect_PollAndDestroyClosedWindow(void *p)
{
    if (p == 0) return 0;
    if (ItemSelect_IsClosed(p) == 0) return (s32)p;
    ItemSelect_DestroyWindow(p);
    return 0;
}
