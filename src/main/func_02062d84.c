#include "types.h"
typedef struct { u8 pad[7]; u8 b7; u16 h8; } S;
typedef struct { u8 pad[0x9f]; u8 b9f; } T;
typedef struct { u8 pad[0x10]; T *p; } R;
typedef struct { u8 pad[0x74]; R *r; } O;
extern S *func_020cb3bc(s32 a);
extern void func_0205e754(O *o, s32 a, s32 b, s32 c);
void func_02062d84(O *o, s32 a, s32 b, s32 c)
{
    S *s1 = func_020cb3bc(b);
    S *s2 = func_020cb3bc(c);
    if (s1->h8 == s2->h8) {
        o->r->p->b9f = s2->b7;
        return;
    }
    func_0205e754(o, a, 1, 0);
    func_0205e754(o, a, 2, 1);
}
