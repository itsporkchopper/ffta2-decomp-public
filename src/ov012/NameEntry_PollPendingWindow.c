#include "types.h"

typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad2[5];
    s16 f8a;
    u8 pad3[0x1f8 - 0x8c];
    void *f1f8;
} O;

extern s32 func_020e5540(void);
extern void func_020e5560(void *);
extern void NameEntry_RequestWindowDestruction(O *);
extern void NameEntry_SetInputBlocked(O *, u32);

void NameEntry_PollPendingWindow(O *o)
{
    if (o->f84 != 3) return;
    if (o->f1f8 == 0) return;
    if (func_020e5540() == 0) return;
    func_020e5560(o->f1f8);
    o->f1f8 = 0;
    if (o->f8a == 0) {
        NameEntry_RequestWindowDestruction(o);
        o->f84 = 4;
    } else {
        NameEntry_SetInputBlocked(o, 0);
        o->f84 = 2;
    }
}
