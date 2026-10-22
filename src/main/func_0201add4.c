#include "types.h"

typedef struct {
    u32 start;
    u32 end;
} Range;

typedef struct Blk {
    u16 magic;
    u16 attr;
    u32 size;
    struct Blk *prev;
    struct Blk *next;
} Blk;

typedef struct {
    Blk *head;
    Blk *tail;
} L2;

extern Blk *func_0201a9f8(L2 *l, Blk *b);
extern Blk *func_0201aa50(Range *r, u16 magic);
extern Blk *func_0201aa20(L2 *l, Blk *n, Blk *after);

BOOL func_0201add4(L2 *l, Range *r)
{
    Range cur;
    Blk *prev;
    Blk *b;

    cur = *r;
    prev = 0;
    for (b = l->head; b != 0; b = b->next) {
        if ((u32)b < r->start) {
            prev = b;
            continue;
        }
        if ((u32)b == r->end) {
            cur.end = b->size + ((u32)b + 0x10);
            func_0201a9f8(l, b);
        }
        break;
    }
    if (prev != 0) {
        u32 pe = prev->size + ((u32)prev + 0x10);
        if (pe == r->start) {
            cur.start = (u32)prev;
            prev = func_0201a9f8(l, prev);
        }
    }
    if (cur.end - cur.start < 0x10) {
        return 0;
    }
    func_0201aa20(l, func_0201aa50(&cur, 0x4652), prev);
    return 1;
}
