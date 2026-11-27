#include "types.h"
#pragma opt_propagation off

typedef struct M {
    u8 pad0[8];
    u32 pad : 19;
    u32 t : 3;
    u32 rest : 10;
    u8 pad0c[0x1b - 0xc];
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u16 f1e;
} M;

extern u8 Graphics_AdvancePolygonId();
extern void UiImage_SetPaletteIndex(M *m, u32 v);

u32 UiElement_ApplyImageListAttributes(M **arr, u32 n, u32 m, u32 v)
{
    u32 i;
    M *last = 0;
    if (arr == 0) return 0xff;
    i = 0;
    goto cond;
body:
    {
        M *e = arr[i];
        u32 k = e->t;
        if (k == 1) {
            i += e->f1e;
        } else if (k == 2) {
            last = e;
            switch (m) {
            case 0:
                last->f1b = Graphics_AdvancePolygonId(e);
                break;
            case 1:
                e->f1b = v;
                v++;
                break;
            case 2:
                e->f1b = v;
                break;
            case 3:
                UiImage_SetPaletteIndex(e, v);
                break;
            }
        }
    }
    i++;
cond:
    if (i < n) goto body;
    if (m != 0 && m != 1 && m != 2) goto neg;
    if (last != 0) v = last->f1b;
    else v = -1;
    goto done;
neg:
    v = -1;
done:
    return v;
}
