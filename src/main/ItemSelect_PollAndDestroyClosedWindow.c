#include "types.h"

extern s32 ItemSelect_IsClosed(void *window);
extern void ItemSelect_DestroyWindow(void *window);

s32 ItemSelect_PollAndDestroyClosedWindow(void *window)
{
    if (window == 0) return 0;
    if (ItemSelect_IsClosed(window) == 0) return (s32)window;
    ItemSelect_DestroyWindow(window);
    return 0;
}
