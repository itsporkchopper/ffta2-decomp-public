#include "types.h"

typedef struct {
    u8 pad[0x1e8];
    u8 *f1e8;
} O;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    u16 h6;
} M;

extern void func_020b37c4(void *p, s32 a, s32 b, s32 c);
extern s32 UiList_GetVisibleRowCount(void *p);
extern void MI_CpuCopy8(void *a, void *b, s32 n);
extern void func_020b3be0(void *p, s32 a, s32 b, s32 c);

void ItemSelect_SetListContents(O *o, M *m)
{
    s32 n;
    u32 v;

    func_020b37c4(o->f1e8, *(s16 *)(o->f1e8 + 0x9e), (s16)m->h2, 0);
    if (m->h2 != 0) {
        n = UiList_GetVisibleRowCount(o->f1e8);
        if (m->h2 <= n) {
            m->h4 = 0;
        } else if (m->h2 - m->h4 < n) {
            m->h4 = m->h2 - n;
        }
        if (m->b1 == 0xff) {
            v = m->h6;
        } else {
            v = (u16)(m->h4 + m->b1);
        }
        if (v >= m->h2) {
            v = (u16)(m->h2 - 1);
        }
        m->h6 = v;
    } else {
        m->h4 = 0;
        m->h6 = 0;
    }
    MI_CpuCopy8(m, (u8 *)o + 0x88, 0x10);
    func_020b3be0(o->f1e8, m->h4, m->h6, 0);
}
