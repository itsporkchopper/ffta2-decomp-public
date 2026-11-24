#include "types.h"
typedef struct O O;
struct O { u8 pad0[8]; void *p; u32 flags; u32 f10; u32 f14; };
extern s32 FSi_TranslateCommand(O *, u32);
extern void FSi_ReleaseCommand(O *, s32);
extern O *FSi_NextCommand(void *);
extern void FSi_ExecuteAsyncCommand(O *);
BOOL func_0200bd04(O *o) {
    s32 r = FSi_TranslateCommand(o, o->f10);
    O *n;
    FSi_ReleaseCommand(o, r);
    n = FSi_NextCommand(o->p);
    if (n != 0) FSi_ExecuteAsyncCommand(n);
    return o->f14 == 0;
}
