#include "types.h"
typedef struct { u32 a, b; } P;
typedef struct { u8 pad[0x56dc]; P p[0x18]; } G;
typedef struct { u32 f0; u8 pad[0x504]; u32 f508; u32 pad2; u32 f510; } O;
extern G *data_0213050c;
extern void func_02009594(void *p, u32 v, u32 n);
void func_020a5828(O *o)
{
    s32 i;
    switch (o->f0) {
    case 2:
        i = 0;
        goto cond;
body:
        if (data_0213050c->p[i].a == 0) {
            data_0213050c->p[i].a = o->f508;
            data_0213050c->p[i].b = o->f510;
            break;
        }
        i++;
cond:
        if (i < 0x18) goto body;
        break;
    case 0:
    case 1:
    case 3:
        break;
    }
    func_02009594(o, 0, 0x520);
}
