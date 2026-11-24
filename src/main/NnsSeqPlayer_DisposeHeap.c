#include "types.h"
typedef struct S { u8 pad[0x8]; u32 f8; u32 *fc; s32 f10; } S;
extern u8 data_02124224[];
extern void func_0201c508(u32 a);
extern void NNS_FndRemoveListObject(void *l, void *c);
void NnsSeqPlayer_DisposeHeap(S *s)
{
    if (s->f8 == 0) return;
    func_0201c508(s->f8);
    if (s->fc != 0) {
        s->fc[2] = 0;
        return;
    }
    NNS_FndRemoveListObject(data_02124224 + s->f10 * 0x24 + 0xc, s);
}
