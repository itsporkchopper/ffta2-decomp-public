#include "types.h"

typedef struct {
    u8 f0;
    u8 pad[3];
    u32 f4;
} E;

extern void func_02030454(u32 p);

void func_020419f0(E *e)
{
    if (e == 0 || e->f4 == 0) {
        return;
    }
    func_02030454(e->f4);
    e->f4 = 0;
    e->f0 = 0;
}
