#include "types.h"
typedef struct {
    u8 pad[0x800];
    u32 f800;
    u8 pad2[1];
    u8 f805;
    u8 f806;
    u8 f807;
} R;
void func_01ff951c(R *r)
{
    r->f806 = 0;
    r->f805 = 0;
    r->f807 = 0;
    r->f800 = 0;
}
