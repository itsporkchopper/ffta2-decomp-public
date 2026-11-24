#include "types.h"
typedef struct { u8 p[2]; u16 h2; u8 b4; } S;
extern s32 SaveData_GetFlag(u32);
extern void SaveData_SetFlag(u32, s32);
extern S *func_020cb308(u32);
extern void SaveData_SetByteVariable(u32, u32);
void func_020f5ee4(u32 x)
{
    u32 id;
    S *s;
    if (x >= 0x80) {
        return;
    }
    id = (u16)(x + 0x184);
    if (SaveData_GetFlag(id) != 0) {
        return;
    }
    SaveData_SetFlag(id, 1);
    s = func_020cb308(x);
    if (s->h2 == 0) {
        return;
    }
    SaveData_SetByteVariable(s->h2, s->b4);
}
