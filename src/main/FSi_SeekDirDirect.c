#include "types.h"
typedef struct { u8 pad0[8]; u32 f8; u32 flags; u8 pad10[0x20]; u32 f30; u16 f34; u16 f36; u32 f38; } O;
extern void FSi_TranslateCommand(O *, u32);
void FSi_SeekDirDirect(O *o, u32 v) {
    o->flags |= 4;
    o->f30 = o->f8;
    o->f38 = 0;
    o->f36 = 0;
    o->f34 = v;
    FSi_TranslateCommand(o, 2);
}
