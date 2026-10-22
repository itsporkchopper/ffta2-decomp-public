#include "types.h"

typedef struct { u32 a, b; } P8;
typedef struct { u8 t; u8 pad; u16 y; u16 x; u8 pad2[6]; } Ent;

extern void func_0200a8d8(P8 *p);
extern u32 func_0200a8f8(u32 a, Ent *e, P8 *p);
extern u32 func_0201cd68(u32 a, u32 b, u32 c, u32 d);

u32 func_0201ce30(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    Ent ent;
    P8 s1;
    P8 s0;
    func_0200a8d8(&s0);
    s1 = s0;
    if (b == 0) {
        return 0;
    }
    if (func_0200a8f8(b, &ent, &s1) != 0) {
        do {
            if (ent.t == 1 && c == ent.x) {
                if (func_0201cd68(a, ent.y, d, e) == 0) {
                    return 0;
                }
            }
        } while (func_0200a8f8(b, &ent, &s1) != 0);
    }
    return 1;
}
