#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } S;
extern s32 FileEntry_HasFreeSlot(void);
void func_02048fec(S *s)
{
    for (;;) {
        if (FileEntry_HasFreeSlot() > 0) return;
        s->f(1);
    }
}
