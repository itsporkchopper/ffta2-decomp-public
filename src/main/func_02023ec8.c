#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

extern G data_02127f14;
extern s32 func_02023f40(void);
extern void Task_Create(u32, void *, u32, u32);
extern void func_02023e54(void);
extern u32 EfxMap_StartSequence(u32, u32);

u32 func_02023ec8(u32 cmd)
{
    if (cmd == 0) {
        return 0;
    }
    if (data_02127f14.b != 0) {
        if (func_02023f40() == 0) {
            Task_Create(4, func_02023e54, 0x800, 0xad);
            return 1;
        }
        if (cmd != 10) {
            data_02127f14.c = cmd;
        }
        return EfxMap_StartSequence(data_02127f14.b, cmd);
    }
    return 0;
}
