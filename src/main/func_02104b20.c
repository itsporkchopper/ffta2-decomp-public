#include "types.h"

typedef struct {
    s32 f0;
    s8 f4;
} A;

typedef struct {
    u8 pad[0x32];
    u8 f32;
    u8 f33;
    s32 f34;
} B;

extern A data_0211e770;
extern s32 data_02132240;
extern B data_02132208;

extern void func_020978fc(void);
extern void func_02104950(void *);
extern void func_0201db30(s32, void *, s32, s32);

void func_02104b20(void)
{
    func_020978fc();
    data_02132240 = 0;
    data_0211e770.f0 = 0x1c;
    data_0211e770.f4 = -1;
    data_02132208.f32 = 0;
    data_02132208.f33 = 0;
    data_02132208.f34 = 0;
    func_0201db30(3, func_02104950, 0x400, 0xbc);
}
