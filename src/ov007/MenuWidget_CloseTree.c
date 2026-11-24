#include "types.h"
typedef struct O {
    u8 pad[0x80];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
} O;
extern void MenuWidget_CloseTree(u8 *o);
void MenuWidget_CloseTree(u8 *a)
{
    O *o = (O *)a;
    if (a == 0) return;
    if (o->b2 != 0) return;
    if (o->b3 != 0) return;
    switch (a[0x7c]) {
    case 0:
        a[0x87] = 0;
        if (*(u8 **)(a + 0xac) != 0) MenuWidget_CloseTree(*(u8 **)(a + 0xac));
        if (*(u8 **)(a + 0xb0) != 0) MenuWidget_CloseTree(*(u8 **)(a + 0xb0));
        if (*(u8 **)(a + 0xb4) != 0) MenuWidget_CloseTree(*(u8 **)(a + 0xb4));
        break;
    case 4:
        a[0x85] = 0;
        if (*(u8 **)(a + 0xe8) != 0) MenuWidget_CloseTree(*(u8 **)(a + 0xe8));
        if (*(u8 **)(a + 0xec) != 0) MenuWidget_CloseTree(*(u8 **)(a + 0xec));
        if (*(u8 **)(a + 0xf0) != 0) MenuWidget_CloseTree(*(u8 **)(a + 0xf0));
        break;
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        break;
    }
    o->b0 = 0;
    o->b1 = 1;
    o->b2 = 1;
}
