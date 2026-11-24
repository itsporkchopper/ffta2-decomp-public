#include "types.h"

typedef struct W W;
struct W {
    u8 tag;
    u32 a;
    u32 pad;
    W *self;
    u32 v;
};

extern void UiObj_Create(s32 a, s32 b, void *fn, void *p);
extern void ItemSelect_HandleWindowEvent(void);

void ItemSelect_CreateWindow(u32 a, u32 v)
{
    W w;
    w.v = v;
    w.a = a;
    w.tag = 2;
    w.self = &w;
    UiObj_Create(0, 0x454, ItemSelect_HandleWindowEvent, &w.pad);
}
