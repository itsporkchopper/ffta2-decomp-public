#include "types.h"
typedef struct { u8 a, b, c, d, e, f; } T;
extern void EfxAux_UpdateSavedNodePositions(void);
extern void func_020bcdbc(void);
extern T *func_020bcd80(void);
extern void func_02022fac(u32 a, u32 b, u32 c, s32 d, s32 e, s32 f);
s32 EventScript_OpApplyAuxPlaybackPositions(u8 *self, u8 *p) {
    T *t;
    if (p[2] == 0) {
        EfxAux_UpdateSavedNodePositions();
        return 0x10;
    }
    func_020bcdbc();
    t = func_020bcd80();
    t->a = p[2];
    t->b = p[3];
    t->c = p[4];
    t->d = p[5];
    t->e = p[6];
    t->f = p[7];
    if (t == 0) return 0x10;
    func_02022fac(t->a, t->b, t->c, (s8)t->d, (s8)t->e, (s8)t->f);
    return 0x10;
}
