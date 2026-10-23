#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[0x1f];
    void *f9c;
} O;
extern s32 func_020e5db4(void *);
s32 func_020f6d08(O *o)
{
    s32 r;
    if (o == 0) return 0;
    if (o->state != 0) return 0;
    if (o->f9c == 0) return 0;
    r = func_020e5db4(o->f9c);
    switch (r) { case 3: case 4: return 1; default: return 0; }
}
