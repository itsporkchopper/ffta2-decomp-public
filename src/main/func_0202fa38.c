#include "types.h"

typedef struct L { u8 pad[0xf4]; u8 *f4; void *f8; } L;
extern void func_02031abc(void *a, L *l);

void func_0202fa38(L *l)
{
    if (l->f4 == 0) return;
    switch (*l->f4) {
    case 0xd:
    case 0xe:
    case 0x10:
    case 0xd2:
    case 0xd4:
    case 0xd5:
    case 0xd6:
        goto c;
    b:
        func_02031abc(l->f8, l);
    c:
        if (l->f8 != 0) goto b;
        break;
    default:
        return;
    }
}
