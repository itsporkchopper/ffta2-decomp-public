#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
typedef struct { u32 f0; void *e[128]; } TT;
extern TT *data_02128f34;
extern H *data_02128f30;
extern void func_0202f8ec(void);
extern void func_020292c8(void);
extern void func_02038e5c(void);
extern void func_02036780(void);
extern void func_02038dd0(s32);
extern void func_020396a4(void *);

void func_02038eac(s32 id)
{
    func_0202f8ec();
    func_020292c8();
    data_02128f30->f40 = 0;
    data_02128f30->f44 = 0;
    func_02038e5c();
    func_02036780();
    {
        TT *t = data_02128f34;
        if (t->e[id] == 0) {
            if (id == 1) {
                goto c1;
b1:
                if (t->e[id] != 0) {
                    func_02038dd0(id);
                    goto out;
                }
                id++;
c1:
                if (id < 0x80) goto b1;
                t = 0;
                goto out;
            }
        } else {
            func_02038dd0(id);
        }
    }
out:
    id = 0;
    goto c2;
b2:
    if (data_02128f30->a[id] != 0) func_020396a4(data_02128f30->a[id]);
    id++;
c2:
    if (id < 0x10) goto b2;
}
