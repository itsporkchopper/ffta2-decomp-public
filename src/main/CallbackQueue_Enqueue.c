#include "types.h"

typedef struct E { u32 fn; u32 fn2; u32 arg; u32 a : 1; u32 q : 2; u32 i : 5; u32 id : 24; } E;
typedef struct Q { s32 head; s32 pad; E e[32]; } Q;
extern u8 gCallbackQueueFirstHeadIndex[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);

u32 CallbackQueue_Enqueue(u32 a, u32 b, u32 c, u32 d)
{
    E *e = 0;
    Q *q;
    s32 h;
    s32 cnt;
    u32 n;
    u32 s = OS_DisableInterrupts();
    q = (Q *)(gCallbackQueueFirstHeadIndex + b * 0x208);
    h = *(s32 *)(gCallbackQueueFirstHeadIndex + b * 0x208);
    cnt = 0;
    goto cond;
body:
    if (q->e[h].fn == 0) {
        e = &q->e[h];
        e->fn2 = d;
        e->arg = c;
        e->fn = a;
        e->q = b;
        e->i = h;
        n = q->pad;
        q->pad = n + 1;
        e->id = n;
        e->a = 1;
        goto done;
    }
    h = (h + 1) % 32;
    cnt++;
cond:
    if (cnt < 0x20) goto body;
done:
    OS_RestoreInterrupts(s);
    return *(u32 *)((u8 *)e + 0xc);
}
