#include "types.h"
typedef struct { u8 p[0xc]; void (*cb)(s32); } W;
extern void Scene_RequestChange(u32 v);
void func_020caa5c(W *w, u32 v)
{
    Scene_RequestChange((u16)v);
    for (;;) {
        w->cb(1);
    }
}
