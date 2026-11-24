#include "types.h"

extern void SpriteInstance_SetAlpha(void *);

void func_ov011_02142b48(u8 *self) {
    SpriteInstance_SetAlpha(self + 4);
}
