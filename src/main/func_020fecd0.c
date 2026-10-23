#include "types.h"
typedef struct { u8 pad[0x81]; u8 b81; } O;
extern void func_020b2658(void);
void func_020fecd0(O *o, u8 v)
{
    if (o == 0) return;
    if (v != 0) {
        o->b81 = v;
        return;
    }
    func_020b2658();
}
