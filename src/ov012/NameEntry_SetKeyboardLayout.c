#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x7c]; u8 *f7c; } W;
typedef struct { u8 pad[0x9c]; W *f9c; } A;
typedef struct { u8 pad[0x1e4]; A *a; u32 pad2; void *b; void *c; void *d; } O;
typedef struct { u8 b; u8 pad[15]; } E;

extern const E data_ov012_02137494[];
extern void NameEntry_SetKeyboardGridLayout(A *, u32);
extern void func_020b1834(void *);
extern void NameEntry_SetLayoutSelectorSelection(void *, u32);
extern void NameEntry_SetKeyboardVariant(O *, u8);
extern void Sound_PlayMenuEffect(u32);

void NameEntry_SetKeyboardLayout(O *o, u8 v)
{
    O *oo = o;
    u8 *p;
    u8 m;
    if (*((u8 *)oo + 0x86) == v) return;
    Sound_PlayMenuEffect(9);
    if (oo->a != 0) {
        NameEntry_SetKeyboardGridLayout(oo->a, v);
        if (oo->a->f9c != 0 && (p = oo->a->f9c->f7c) != 0) {
            func_020b1834(p + 0x24);
        }
    }
    if (oo->b != 0) {
        NameEntry_SetLayoutSelectorSelection(oo->b, v);
    }
    *((u8 *)oo + 0x86) = v;
    m = (*((u8 *)oo + 0x86) >= 3) ? 0 : data_ov012_02137494[*((u8 *)oo + 0x86)].b;
    if (*((u8 *)oo + 0x87) >= (u8)m) {
        NameEntry_SetKeyboardVariant(oo, 0);
    }
}
