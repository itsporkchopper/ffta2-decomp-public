#include "types.h"

typedef struct { u8 pad[0x11]; u8 f11; } Q;
typedef struct { u8 pad[0x48]; s32 f48; } R;
extern R *func_0208a404(void *);
extern s32 func_02089ea8(void *, s32);
extern void func_02089df4(void *);
extern s32 SaveMenu_RunSceneSaveSequence(void *);
extern Q *func_020bcb88(void);
extern s32 func_02089d88(void *);
extern s32 func_02089dac(void *);
extern void System_RunOptionsMenu(void *);
extern void func_02089e6c(void *);

void func_0208a1c0(void *a)
{
    R *r;
    s32 go;
    s32 v;
    s32 z1, z2, z3;
    r = func_0208a404(a);
    z1 = z2 = z3 = v = 0;
    go = 1;
    goto cond;
body:
    v = func_02089ea8(a, v);
    switch (v) {
    case -1:
        go = z3;
        break;
    case 0:
        func_02089df4(a);
        break;
    case 1:
        if (SaveMenu_RunSceneSaveSequence(a) == 0) go = z2;
        break;
    case 2:
        if (func_020bcb88()->f11 != 0) {
            if (func_02089d88(a) == 0) go = z1;
        } else {
            if (func_02089dac(a) == 0) go = 0;
        }
        break;
    case 3:
        System_RunOptionsMenu(a);
        break;
    case 4:
        func_02089e6c(a);
        break;
    }
cond:
    if (go != 0) goto body;
    r->f48 = 0;
}
