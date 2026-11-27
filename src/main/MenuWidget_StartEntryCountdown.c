#include "types.h"
typedef struct { u8 st : 4; u8 m : 3; u8 pad : 1; u8 b1; } R;
typedef struct { u8 p[0xd]; u8 b0d; } T;
extern R *func_020f21b8(u32 id);
extern T *func_020cb288(u32 id);
extern void MenuWidget_TransitionEntryState(u32 id, u32 a, u32 b);
void MenuWidget_StartEntryCountdown(u32 id)
{
    R *r = func_020f21b8(id);
    T *t = func_020cb288(id);
    if (r->st != 1) return;
    MenuWidget_TransitionEntryState(id, 2, 0);
    r->m = 1;
    r->b1 = t->b0d;
}
