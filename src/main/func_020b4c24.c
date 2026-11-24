#include "types.h"

typedef struct W {
    u8 pad[0x8c];
    void *f8c;
    u8 pad2[0x34];
    u32 pad0 : 12;
    u32 flag : 1;
    u32 rest : 19;
} W;

extern void HitRects_Init(void *p);
extern void func_020b4ad4(W *w, void *p, s32 a, s32 b);
extern void func_020b49e8(W *w, void *p);

void func_020b4c24(W *w, void *p, s32 a, u32 b)
{
    HitRects_Init(p);
    w->f8c = p;
    w->flag = b;
    if (b != 0) {
        return;
    }
    func_020b4ad4(w, p, a, 1);
    func_020b49e8(w, p);
}
