#include "types.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x11c - 0x18];
    s32 f11c;
    u8 pad120[0x148 - 0x120];
    u32 b0 : 4;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
} N;

typedef struct {
    N *head;
    N *head2;
    u8 c8;
    u8 c9;
} L;

extern L data_021299d0;
extern void func_020a18a4(s32 a, s32 *b);
extern void Mem_FreeThunk(s32 p);
extern void DList_RemoveAndFree(N *n, L *l);

void func_0204bdac(N *n)
{
    if (n == 0) return;
    if (n->f14 != -1) {
        if (n->b7 == 0) {
            if (n->b6 == 0) {
                func_020a18a4(1, &n->f14);
            } else {
                func_020a18a4(8, &n->f14);
            }
        }
    }
    if (n->b4 != 0) {
        Mem_FreeThunk(n->f11c);
        n->f11c = 0;
    }
    DList_RemoveAndFree(n, &data_021299d0);
    data_021299d0.c8--;
}
