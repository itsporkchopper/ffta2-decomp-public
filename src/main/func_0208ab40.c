#include "types.h"

typedef struct { u8 b0; u8 pad[3]; s32 f4; } E9C;
typedef struct { u8 pad[8]; s32 f8; } T;
extern E9C data_0212ee9c;
extern s32 func_02089448(void);
extern T *Task_Create(s32, void *, s32, s32);
extern void Scene_SetMenuTaskHandle(T *);
extern void func_0208abe0(s32);
extern void func_0208aac4(void);

void func_0208ab40(s32 a, s32 b)
{
    T *t;
    if (func_02089448() != 0) return;
    t = Task_Create(0, func_0208aac4, 0, 0xb0);
    t->f8 = 0;
    Scene_SetMenuTaskHandle(t);
    if (b != 0) {
        func_0208abe0(a);
        data_0212ee9c.b0 = 3;
    } else {
        func_0208abe0(0);
        data_0212ee9c.b0 = 7;
    }
}
