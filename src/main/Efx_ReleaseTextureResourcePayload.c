#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 f18, f1c;
    u8 pad1[0xa0 - 0x20];
    u8 a0, a1, a2;
    u8 fl : 1;
    u16 a4, a6, a8, aa;
    u8 pad2[4];
    u32 b0, b4, b8, bc;
    u8 c0, c1;
} N;

extern void Mem_FreeAny(u32);
extern s32 Heap_FreeById(s32, void *);

void Efx_ReleaseTextureResourcePayload(N *n) {
    if (n->fl == 0) {
        if (n->b0 != 0) Mem_FreeAny(n->b0);
        if (n->b4 != 0) Mem_FreeAny(n->b4);
        if (n->b8 != -1) {
            if (Heap_FreeById(1, &n->b8) == 0) {
                if (Heap_FreeById(2, &n->b8) == 0) {
                    Heap_FreeById(0, &n->b8);
                }
            }
        }
        if (n->bc != -1) {
            Heap_FreeById(3, &n->bc);
        }
    }
    n->a0 = 0;
    n->a1 = 0;
    n->a2 = 0;
    n->a4 = 0;
    n->a6 = 0;
    n->a8 = 0;
    n->aa = 0;
    n->b0 = 0;
    n->b4 = 0;
    n->f18 = 0;
    n->f1c = 0;
    n->fl = 0;
    n->c0 = 0;
    n->c1 = 0;
}
