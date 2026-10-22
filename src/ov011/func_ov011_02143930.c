#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 *w8;
} Self;

extern void func_0203cc98(void *);
extern void func_0203d0f0(void *);
extern void func_0203f180(void *);

void func_ov011_02143930(Self *self) {
    u8 *p = self->w8;
    func_0203cc98(p);
    func_0203d0f0(p);
    func_0203f180(p + 0x1ec + 0x3c00);
}
