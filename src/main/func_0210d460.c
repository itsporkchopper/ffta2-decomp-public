#include "types.h"

typedef struct {
    u16 h;
    u16 pad;
    u8 buf[0x1b8];
} S;

extern s32 func_0210d28c(void);
extern void SaveMenu_SetRememberedSlotIndex(s32 v);
extern void func_0210d020(void);
extern s32 SaveMenu_ProbeBackupCapacity(void *h);
extern s32 func_0210d52c(s32 a, void *b, void *c);
extern s32 func_0210d230(void *b);
extern void func_0210d3cc(void *b);
extern s32 func_0210d16c(s32 o, void *h, void *buf, s32 n, s32 c);
extern s32 func_0210d2fc(void *h, s32 n);
extern void OS_ReleaseLockID(u32 h);

s32 func_0210d460(void)
{
    S s;
    s32 r4;
    s32 r5;
    s32 r6 = 0;
    func_0210d28c();
    SaveMenu_SetRememberedSlotIndex(-1);
    func_0210d020();
    r5 = SaveMenu_ProbeBackupCapacity(&s.h);
    if (r5 < 0) return 1;
    r4 = func_0210d52c(r6, s.buf, &s.h);
    if (r4 == 0) {
        if (func_0210d230(s.buf) == 1) {
            func_0210d3cc(s.buf);
            r4 = func_0210d16c(r6, &s.h, s.buf, 0x1b8, r6);
            r6 = 1;
        }
        if (r4 == 0) r4 = func_0210d2fc(&s.h, r5);
    }
    OS_ReleaseLockID(s.h);
    s.h = 0;
    if (r4 != 1) return 0;
    if (r6 == 1) return 0x400;
    return 1;
}
